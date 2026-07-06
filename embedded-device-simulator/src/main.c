#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "event_manager.h"
#include "sensor_module.h"
#include "scheduler.h"
#include "network_stack.h"
#include "logger.h"
#include "ota_manager.h"
#include "can_bus.h"
#include "cli_terminal.h"
#include "config_loader.h"

int main(int argc, char **argv) {
    const char *config_path = (argc > 1) ? argv[1] : "config/config.ini";

    srand((unsigned int)time(NULL));

    /* --- Configuration --- */
    if (config_load(config_path) != 0) {
        fprintf(stderr, "warning: running with built-in defaults (no config loaded)\n");
    }

    /* --- Event Manager: central hub, must init before anyone subscribes --- */
    event_manager_init();

    /* --- Consumers subscribe first so they don't miss early events --- */
    logger_init(config_get("logger", "log_file", "logs/simulator.log"));
    ota_manager_init();
    can_bus_init();

    /* --- Producers --- */
    sensor_module_init();
    network_stack_init();
    scheduler_init();

    int sensor_period  = config_get_int("scheduler", "sensor_period_ticks", 2);
    int network_period = config_get_int("scheduler", "network_period_ticks", 3);

    scheduler_register_task("sensor_module", sensor_module_update, (uint32_t)sensor_period);
    scheduler_register_task("network_stack", network_stack_poll, (uint32_t)network_period);

    logger_log(LOG_INFO, "Embedded Device Simulator started (device=%s fw=%s)",
               config_get("device", "name", "unknown"),
               config_get("device", "firmware_version", "0.0.0"));

    /* --- Hand control to the CLI Terminal --- */
    cli_terminal_run();

    logger_log(LOG_INFO, "Simulator shutting down");
    logger_shutdown();
    event_manager_shutdown();

    return 0;
}
