#ifndef CONFIG_LOADER_H
#define CONFIG_LOADER_H

/* Minimal INI-style config loader: [section] + key=value lines. */

int config_load(const char *path);

/* Returns the value for [section]/key, or default_value if not found. */
const char *config_get(const char *section, const char *key, const char *default_value);
int         config_get_int(const char *section, const char *key, int default_value);

void config_print_all(void);

#endif /* CONFIG_LOADER_H */
