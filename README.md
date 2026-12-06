 # STM32C0 FreeRTOS Fault & Sensor Telemetry Node

Priority-preemptive **FreeRTOS** multi-tasking firmware architecture in Embedded C for the **STM32C031C6 (ARM Cortex-M0+)**, designed around deterministic task priorities, inter-task queue messaging, and fault-state telemetry reporting.

## Task & IPC Architecture
- **Sensor Acquisition Task (Medium Priority):** Periodically samples voltage/current/temperature telemetry and posts structured sensor frames to a FreeRTOS queue.
- **Fault Monitor & Safety Task (High Priority):** Evaluates out-of-range thresholds, latches fault flags, and enforces safe output state transitions without blocking lower-priority logging.
- **UART Telemetry Logger Task (Low Priority):** Drains queued telemetry and fault events over serial (`115200 bps`) without delaying real-time fault response.

## Repository Structure
- `Inc/` — Task/queue definitions, fault codes, and shared telemetry structures
- `Src/` — FreeRTOS task implementations, fault state logic, and application entry point
