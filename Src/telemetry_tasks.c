#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "telemetry_types.h"

extern FaultCode_t FaultMonitor_Evaluate(const TelemetrySample_t *sample, FaultEvent_t *out_event);

static QueueHandle_t xTelemetryQueue = NULL;
static QueueHandle_t xFaultQueue = NULL;

static void vSensorAcquisitionTask(void *pvParameters) {
    (void)pvParameters;
    TickType_t xLastWakeTime = xTaskGetTickCount();
    const TickType_t xPeriod = pdMS_TO_TICKS(50U);
    uint16_t step = 0U;

    for (;;) {
        TelemetrySample_t sample;
        sample.tick_ms = (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
        sample.bus_voltage_mv = (uint16_t)(12400U + ((step % 20U) * 50U));
        sample.load_current_ma = (int16_t)(1200 + ((step % 15U) * 100));
        sample.temp_decideg_c = (int16_t)(340 + ((step % 25U) * 10));
        sample.active_fault = FAULT_NONE;
        step++;

        if (xTelemetryQueue != NULL) {
            (void)xQueueSend(xTelemetryQueue, &sample, 0U);
        }

        vTaskDelayUntil(&xLastWakeTime, xPeriod);
    }
}

static void vFaultMonitorTask(void *pvParameters) {
    (void)pvParameters;
    TelemetrySample_t latest_sample;
    FaultEvent_t fault_event;

    for (;;) {
        if ((xTelemetryQueue != NULL) &&
            (xQueueReceive(xTelemetryQueue, &latest_sample, portMAX_DELAY) == pdPASS)) {
            FaultCode_t active = FaultMonitor_Evaluate(&latest_sample, &fault_event);
            if ((active != FAULT_NONE) && (xFaultQueue != NULL)) {
                (void)xQueueSendToFront(xFaultQueue, &fault_event, 0U);
            }
        }
    }
}

static void vTelemetryLoggerTask(void *pvParameters) {
    (void)pvParameters;
    TelemetrySample_t log_sample;
    FaultEvent_t log_fault;

    for (;;) {
        if ((xFaultQueue != NULL) &&
            (xQueueReceive(xFaultQueue, &log_fault, 0U) == pdPASS)) {
            /* Hook UART TX DMA/ring-buffer frame output for latched fault event */
            (void)log_fault;
        }

        if ((xTelemetryQueue != NULL) &&
            (xQueueReceive(xTelemetryQueue, &log_sample, pdMS_TO_TICKS(100U)) == pdPASS)) {
            /* Hook UART telemetry frame formatting at 115200 bps */
            (void)log_sample;
        }
    }
}

void TelemetryRTOS_Start(void) {
    xTelemetryQueue = xQueueCreate(16U, sizeof(TelemetrySample_t));
    xFaultQueue = xQueueCreate(8U, sizeof(FaultEvent_t));

    if ((xTelemetryQueue != NULL) && (xFaultQueue != NULL)) {
        (void)xTaskCreate(vSensorAcquisitionTask, "SensorAcq", 256U, NULL, 2U, NULL);
        (void)xTaskCreate(vFaultMonitorTask, "FaultMon", 256U, NULL, 4U, NULL);
        (void)xTaskCreate(vTelemetryLoggerTask, "UartLog", 256U, NULL, 1U, NULL);
        vTaskStartScheduler();
    }
}
