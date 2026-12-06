#include "telemetry_types.h"

#define BUS_VOLTAGE_MAX_MV      28000U
#define BUS_VOLTAGE_MIN_MV      9000U
#define LOAD_CURRENT_MAX_MA     5000
#define TEMP_MAX_DECIDEG_C      850

static FaultEvent_t g_latched_fault = {
    .code = FAULT_NONE,
    .timestamp_ms = 0U,
    .raw_value = 0U,
    .latched = false
};

FaultCode_t FaultMonitor_Evaluate(const TelemetrySample_t *sample, FaultEvent_t *out_event) {
    FaultCode_t detected = FAULT_NONE;
    uint32_t raw_val = 0U;

    if (sample == NULL) {
        return FAULT_NONE;
    }

    if (sample->bus_voltage_mv > BUS_VOLTAGE_MAX_MV) {
        detected = FAULT_OVER_VOLTAGE;
        raw_val = sample->bus_voltage_mv;
    } else if (sample->bus_voltage_mv < BUS_VOLTAGE_MIN_MV) {
        detected = FAULT_UNDER_VOLTAGE;
        raw_val = sample->bus_voltage_mv;
    } else if (sample->load_current_ma > LOAD_CURRENT_MAX_MA) {
        detected = FAULT_OVER_CURRENT;
        raw_val = (uint32_t)sample->load_current_ma;
    } else if (sample->temp_decideg_c > TEMP_MAX_DECIDEG_C) {
        detected = FAULT_OVER_TEMP;
        raw_val = (uint32_t)sample->temp_decideg_c;
    }

    if ((detected != FAULT_NONE) && (!g_latched_fault.latched)) {
        g_latched_fault.code = detected;
        g_latched_fault.timestamp_ms = sample->tick_ms;
        g_latched_fault.raw_value = raw_val;
        g_latched_fault.latched = true;
    }

    if (out_event != NULL) {
        *out_event = g_latched_fault;
    }

    return g_latched_fault.code;
}

void FaultMonitor_ClearLatch(void) {
    g_latched_fault.code = FAULT_NONE;
    g_latched_fault.timestamp_ms = 0U;
    g_latched_fault.raw_value = 0U;
    g_latched_fault.latched = false;
}
