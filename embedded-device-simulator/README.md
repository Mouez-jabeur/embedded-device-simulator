# Embedded Device Simulator

A modular C skeleton matching the architecture:

```
                    Embedded Device Simulator
                          │
      ┌───────────────────┼───────────────────┐
      │                   │                   │
 Sensor Module       Scheduler         Network Stack
      │                   │                   │
      └───────────────────┼───────────────────┘
                          │
                    Event Manager
                          │
         ┌────────────────┼──────────────┐
         │                │              │
      Logger         OTA Manager      CAN Bus
         │                │              │
         └────────────────┼──────────────┘
                          │
                     CLI Terminal
                          │
                  Configuration Files
```

## How it fits together

- **Event Manager** (`event_manager.h/c`) is the hub. It's a small pub/sub
  system with a fixed-size FIFO queue: producers `event_manager_publish()`,
  consumers `event_manager_subscribe()` to an `EventType`, and
  `event_manager_process()` drains the queue and dispatches to subscribers.
- **Sensor Module, Scheduler, Network Stack** are producers. The Scheduler
  drives simulated time — it calls the Sensor Module and Network Stack on a
  configurable period (in ticks) and publishes `EVENT_SCHEDULER_TICK` itself.
- **Logger, OTA Manager, CAN Bus** are consumers. Logger subscribes to almost
  everything and writes to stdout + a log file. OTA Manager and CAN Bus mostly
  act on direct calls (e.g. from the CLI) but also publish events the Logger
  picks up.
- **CLI Terminal** (`cli_terminal.c`) is the human interface — it drives the
  scheduler forward, triggers OTA/CAN/network actions, and reports status.
- **Configuration Files** (`config/config.ini`) are loaded once at startup by
  a minimal INI parser (`config_loader.c`) and read by every module that needs
  tunable values (log file path, task periods, etc).

Everything currently simulates hardware with `rand()` — swap those calls out
for real driver code when you're ready to target actual hardware.

## Build & Run (VS Code)

1. Install the **C/C++** extension (ms-vscode.cpptools) if you don't have it.
2. Open this folder in VS Code.
3. Press `Ctrl+Shift+B` (or Terminal → Run Task → "Build") to configure +
   build via CMake.
4. Run the "Run Simulator" task, or press `F5` to build-and-debug with gdb.

## Build & Run (terminal)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/embedded_simulator
```

## CLI commands

```
help                  Show this help
tick [n]              Advance the scheduler by n ticks (default 1)
status                Show scheduler/network/OTA status
tasks                 List scheduled tasks
sensor                Print last sensor reading
net send <text>       Simulate sending a network packet
net link <up|down>    Set simulated link state
ota start <version>   Begin a simulated OTA update
can send <id> <b1..>  Send a CAN frame, e.g. 'can send 100 DE AD BE EF'
config                Print loaded configuration
quit / exit           Leave the CLI
```

Try this session:

```
sim> tick 3
sim> status
sim> ota start 1.2.0
sim> tick
sim> can send 100 DE AD BE EF
sim> net send hello-world
sim> quit
```

## Extending it

- Add a new `EventType` in `event_manager.h`, publish it from a producer,
  subscribe to it from a consumer.
- Add a new scheduled task with `scheduler_register_task(name, fn, period)`.
- Add new config keys to `config/config.ini` and read them with
  `config_get()` / `config_get_int()`.
- Swap the simulated `rand()`-based logic in `sensor_module.c` /
  `network_stack.c` for real peripheral/driver code when porting to hardware.
