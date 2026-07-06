#ifndef CLI_TERMINAL_H
#define CLI_TERMINAL_H

/* Blocking interactive command loop. Reads from stdin until the
 * user types 'quit'/'exit'. */
void cli_terminal_run(void);

#endif /* CLI_TERMINAL_H */
