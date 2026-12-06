#include "FreeRTOS.h"
#include "task.h"

extern void TelemetryRTOS_Start(void);

int main(void) {
    /* System clock and peripheral initialization go here before scheduler start */
    TelemetryRTOS_Start();

    for (;;) {
        /* Should never reach here once FreeRTOS scheduler is running */
    }
}

void vApplicationMallocFailedHook(void) {
    taskDISABLE_INTERRUPTS();
    for (;;) {}
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) {
    (void)xTask;
    (void)pcTaskName;
    taskDISABLE_INTERRUPTS();
    for (;;) {}
}
