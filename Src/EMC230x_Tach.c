#include "EMC230x_Private.h"

/*
 * EMC230x_Tach.c
 *
 * Responsibilities:
 *   - Read 13-bit tach count from EMC230x tach registers
 *   - Convert tach count to RPM
 *   - Convert RPM to tach target count
 *   - Provide public RPM readback API
 *
 * Notes:
 *   The EMC230x tach value is a period measurement:
 *     larger count  = slower fan
 *     smaller count = faster fan
 *
 *   The driver assumes the common 2-pole fan conversion model used by
 *   the simplified datasheet equation.
 */

/* -------------------------------------------------------------------------- */
/* Local helpers                                                              */
/* -------------------------------------------------------------------------- */

static uint16_t EMC230x_GetRangeMultiplier(EMC230x_Range_t range) {
  /*
   * Datasheet simplified formula:
   *
   *   RPM = (3932160 * m) / COUNT
   *
   * RANGE changes m.
   *
   * Common decode used by EMC230x-style fan controllers:
   *   RANGE_500_RPM  -> m = 1
   *   RANGE_1000_RPM -> m = 2
   *   RANGE_2000_RPM -> m = 4
   *   RANGE_4000_RPM -> m = 8
   */
  switch (range) {
  case EMC230X_RANGE_500_RPM:
    return 1U;

  case EMC230X_RANGE_1000_RPM:
    return 2U;

  case EMC230X_RANGE_2000_RPM:
    return 4U;

  case EMC230X_RANGE_4000_RPM:
    return 8U;

  default:
    return 1U;
  }
}

static uint16_t EMC230x_GetEdgesMultiplierNumerator(EMC230x_TachEdges_t edges) {
  /*
   * Table 4-7 says:
   *
   *   3 edges -> effective multiplier 0.5
   *   5 edges -> effective multiplier 1
   *   7 edges -> effective multiplier 1.5
   *   9 edges -> effective multiplier 2
   *
   * To avoid floating point:
   *
   *   0.5 -> numerator 1, denominator 2
   *   1.0 -> numerator 2, denominator 2
   *   1.5 -> numerator 3, denominator 2
   *   2.0 -> numerator 4, denominator 2
   */
  switch (edges) {
  case EMC230X_EDGES_3:
    return 1U;

  case EMC230X_EDGES_5:
    return 2U;

  case EMC230X_EDGES_7:
    return 3U;

  case EMC230X_EDGES_9:
    return 4U;

  default:
    return 2U;
  }
}

EMC230x_Status_t EMC230x_ReadFanTachConfig(EMC230x_Handle_t *dev,
                                           EMC230x_Fan_t fan,
                                           EMC230x_TachEdges_t *edges,
                                           EMC230x_Range_t *range) {
  EMC230x_Status_t status;
  uint8_t config1;
  uint8_t edge_bits;
  uint8_t range_bits;

  if (edges == NULL || range == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230x_fan_regs[fan].config1, &config1);
  if (status != EMC230X_OK) {
    return status;
  }

  edge_bits = EMC230X_GET_FIELD(config1, EMC230X_FAN_CFG1_EDGES_SHIFT,
                                EMC230X_FAN_CFG1_EDGES_MASK);

  range_bits = EMC230X_GET_FIELD(config1, EMC230X_FAN_CFG1_RANGE_SHIFT,
                                 EMC230X_FAN_CFG1_RANGE_MASK);

  *edges = (EMC230x_TachEdges_t)edge_bits;
  *range = (EMC230x_Range_t)range_bits;

  return EMC230X_OK;
}

/* -------------------------------------------------------------------------- */
/* Public conversion helpers                                                  */
/* -------------------------------------------------------------------------- */

uint16_t EMC230x_TachCountToRpm(uint16_t tach_count, EMC230x_TachEdges_t edges,
                                EMC230x_Range_t range) {
  uint32_t numerator;
  uint32_t rpm;
  uint16_t range_multiplier;
  uint16_t edge_multiplier_num;

  if (tach_count == 0U || tach_count > EMC230X_TACH_COUNT_MAX) {
    return 0U;
  }

  range_multiplier = EMC230x_GetRangeMultiplier(range);
  edge_multiplier_num = EMC230x_GetEdgesMultiplierNumerator(edges);

  /*
   * Base simplified equation for common 5-edge case:
   *
   *   RPM = (3932160 * range_multiplier) / tach_count
   *
   * Then adjust for edge selection:
   *
   *   3 edges -> x0.5
   *   5 edges -> x1
   *   7 edges -> x1.5
   *   9 edges -> x2
   *
   * We use /2 because the edge multiplier numerator is scaled by 2.
   */
  numerator = 3932160UL;
  numerator *= (uint32_t)range_multiplier;
  numerator *= (uint32_t)edge_multiplier_num;

  rpm = (numerator + (uint32_t)tach_count) / ((uint32_t)tach_count * 2UL);

  if (rpm > 65535UL) {
    return 65535U;
  }

  return (uint16_t)rpm;
}

uint16_t EMC230x_RpmToTachCount(uint16_t rpm, EMC230x_TachEdges_t edges,
                                EMC230x_Range_t range) {
  uint32_t numerator;
  uint32_t count;
  uint16_t range_multiplier;
  uint16_t edge_multiplier_num;

  if (rpm == 0U) {
    return EMC230X_TACH_TARGET_DISABLE;
  }

  range_multiplier = EMC230x_GetRangeMultiplier(range);
  edge_multiplier_num = EMC230x_GetEdgesMultiplierNumerator(edges);

  /*
   * Rearranged from:
   *
   *   RPM = (3932160 * range_multiplier * edge_factor) / COUNT
   *
   * Therefore:
   *
   *   COUNT = (3932160 * range_multiplier * edge_factor) / RPM
   */
  numerator = 3932160UL;
  numerator *= (uint32_t)range_multiplier;
  numerator *= (uint32_t)edge_multiplier_num;

  count = (numerator + (uint32_t)rpm) / ((uint32_t)rpm * 2UL);

  if (count == 0UL) {
    count = 1UL;
  }

  if (count > EMC230X_TACH_COUNT_MAX) {
    count = EMC230X_TACH_COUNT_MAX;
  }

  return (uint16_t)count;
}

/* -------------------------------------------------------------------------- */
/* Public tach readback                                                       */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_GetTachCount(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                      uint16_t *tach_count) {
  EMC230x_Status_t status;

  if (tach_count == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  return EMC230x_ReadTach13(dev, EMC230x_fan_regs[fan].tach_read_high,
                            EMC230x_fan_regs[fan].tach_read_low, tach_count);
}

EMC230x_Status_t EMC230x_GetRPM(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                uint16_t *rpm) {
  EMC230x_Status_t status;
  uint16_t tach_count;
  EMC230x_TachEdges_t edges;
  EMC230x_Range_t range;

  if (rpm == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_GetTachCount(dev, fan, &tach_count);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * Tach count values of 0 or max usually mean invalid/not spinning/
   * disabled depending on the fan state. Return RPM = 0 instead of
   * producing a misleading speed.
   */
  if (tach_count == 0U || tach_count >= EMC230X_TACH_COUNT_MAX) {
    *rpm = 0U;
    return EMC230X_OK;
  }

  status = EMC230x_ReadFanTachConfig(dev, fan, &edges, &range);
  if (status != EMC230X_OK) {
    return status;
  }

  *rpm = EMC230x_TachCountToRpm(tach_count, edges, range);

  return EMC230X_OK;
}
