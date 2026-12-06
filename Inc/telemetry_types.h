#ifndef TELEMETRY_TYPES_H
#define TELEMETRY_TYPES_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    FAULT_NONE = 0U,
    FAULT_OVER_VOLTAGE,
    FAULT_UNDER_VOLTAGE,
    FAULT_OVER_CURRENT,
    FAULT_OVER_TEMP
} FaultCode_t;

typedef struct {
    uint32_t tick_ms;
    uint16_t bus_voltage_mv;
    int16_t  load_current_ma;
    int16_t  temp_decideg_c;
    FaultCode_t active_fault;
} TelemetrySample_t;

typedef struct {
    FaultCode_t code;
    uint32_t    timestamp_ms;
    uint32_t    raw_value;
    bool        latched;
} FaultEvent_t;

#endif /* TELEMETRY_TYPES_H */
