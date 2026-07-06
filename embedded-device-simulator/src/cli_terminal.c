#include "cli_terminal.h"
#include "scheduler.h"
#include "event_manager.h"
#include "sensor_module.h"
#include "network_stack.h"
#include "ota_manager.h"
#include "can_bus.h"
#include "logger.h"
#include "config_loader.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void print_help(void) {
    printf(
        "Available commands:\n"
        "  help                  Show this help\n"
        "  tick [n]              Advance the scheduler by n ticks (default 1)\n"
        "  status                Show scheduler/network/OTA status\n"
        "  tasks                 List scheduled tasks\n"
        "  sensor                Print last sensor reading\n"
        "  net send <text>       Simulate sending a network packet\n"
        "  net link <up|down>    Set simulated link state\n"
        "  ota start <version>   Begin a simulated OTA update\n"
        "  can send <id> <b1..>  Send a CAN frame, e.g. 'can send 100 DE AD BE EF'\n"
        "  config                Print loaded configuration\n"
        "  quit / exit           Leave the CLI\n"
    );
}

static void print_status(void) {
    printf("  tick:        %u\n", scheduler_current_tick());
    printf("  link state:  %s\n", network_stack_link_state() == LINK_UP ? "UP" : "DOWN");
    printf("  ota state:   %s\n", ota_manager_state_str(ota_manager_get_state()));
    printf("  pending evt: %zu\n", event_manager_pending_count());
}

static void cmd_tick(char *arg) {
    int n = 1;
    if (arg && strlen(arg) > 0) n = atoi(arg);
    if (n <= 0) n = 1;

    for (int i = 0; i < n; i++) {
        scheduler_tick();
        event_manager_process();
    }
    printf("  advanced %d tick(s) -> now at tick %u\n", n, scheduler_current_tick());
}

static void cmd_net(char *rest) {
    char sub[32] = {0};
    char arg[192] = {0};
    sscanf(rest, "%31s %191[^\n]", sub, arg);

    if (strcmp(sub, "send") == 0) {
        network_stack_send(arg, (int)strlen(arg));
        event_manager_process();
        printf("  sent packet: \"%s\"\n", arg);
    } else if (strcmp(sub, "link") == 0) {
        if (strcmp(arg, "up") == 0) {
            network_stack_set_link_state(LINK_UP);
            printf("  link set UP\n");
        } else if (strcmp(arg, "down") == 0) {
            network_stack_set_link_state(LINK_DOWN);
            printf("  link set DOWN\n");
        } else {
            printf("  usage: net link <up|down>\n");
        }
    } else {
        printf("  usage: net send <text> | net link <up|down>\n");
    }
}

static void cmd_ota(char *rest) {
    char sub[32] = {0};
    char version[32] = {0};
    sscanf(rest, "%31s %31s", sub, version);

    if (strcmp(sub, "start") == 0) {
        if (strlen(version) == 0) strcpy(version, "1.0.1");
        ota_manager_start_update(version);
        event_manager_process();
        printf("  OTA update started for version %s\n", version);
    } else {
        printf("  usage: ota start <version>\n");
    }
}

static void cmd_can(char *rest) {
    char sub[32] = {0};
    char id_str[16] = {0};
    char rest2[192] = {0};
    sscanf(rest, "%31s %15s %191[^\n]", sub, id_str, rest2);

    if (strcmp(sub, "send") != 0) {
        printf("  usage: can send <id_hex> <byte1_hex> [byte2_hex ...]\n");
        return;
    }

    uint32_t id = (uint32_t)strtoul(id_str, NULL, 16);
    uint8_t data[CAN_MAX_DLC] = {0};
    uint8_t dlc = 0;

    char *tok = strtok(rest2, " ");
    while (tok != NULL && dlc < CAN_MAX_DLC) {
        data[dlc++] = (uint8_t)strtoul(tok, NULL, 16);
        tok = strtok(NULL, " ");
    }

    can_bus_send(id, data, dlc);
    event_manager_process();
    can_bus_print_last();
}

void cli_terminal_run(void) {
    char line[256];

    printf("Embedded Device Simulator CLI. Type 'help' for commands.\n");

    for (;;) {
        printf("sim> ");
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin)) {
            printf("\n");
            break; /* EOF, e.g. Ctrl+D */
        }

        /* strip trailing newline */
        line[strcspn(line, "\n")] = '\0';

        char cmd[32] = {0};
        char rest[224] = {0};
        sscanf(line, "%31s %223[^\n]", cmd, rest);

        if (strlen(cmd) == 0) {
            continue;
        } else if (strcmp(cmd, "help") == 0) {
            print_help();
        } else if (strcmp(cmd, "tick") == 0) {
            cmd_tick(rest);
        } else if (strcmp(cmd, "status") == 0) {
            print_status();
        } else if (strcmp(cmd, "tasks") == 0) {
            scheduler_print_tasks();
        } else if (strcmp(cmd, "sensor") == 0) {
            SensorReading r = sensor_module_last_reading();
            printf("  #%d temp=%.2fC volt=%.2fV\n", r.sequence, r.temperature_c, r.voltage_v);
        } else if (strcmp(cmd, "net") == 0) {
            cmd_net(rest);
        } else if (strcmp(cmd, "ota") == 0) {
            cmd_ota(rest);
        } else if (strcmp(cmd, "can") == 0) {
            cmd_can(rest);
        } else if (strcmp(cmd, "config") == 0) {
            config_print_all();
        } else if (strcmp(cmd, "quit") == 0 || strcmp(cmd, "exit") == 0) {
            printf("Shutting down simulator.\n");
            break;
        } else {
            printf("  unknown command '%s'. Type 'help'.\n", cmd);
        }
    }
}
