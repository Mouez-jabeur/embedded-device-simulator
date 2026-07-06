#include "config_loader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define CONFIG_MAX_ENTRIES 64
#define CONFIG_MAX_LEN 64

typedef struct {
    char section[CONFIG_MAX_LEN];
    char key[CONFIG_MAX_LEN];
    char value[CONFIG_MAX_LEN];
} ConfigEntry;

static ConfigEntry s_entries[CONFIG_MAX_ENTRIES];
static int s_entry_count = 0;

static char *trim(char *s) {
    while (isspace((unsigned char)*s)) s++;
    if (*s == 0) return s;
    char *end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end)) *end-- = '\0';
    return s;
}

int config_load(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "[config_loader] could not open '%s'\n", path);
        return -1;
    }

    char line[256];
    char current_section[CONFIG_MAX_LEN] = "";
    s_entry_count = 0;

    while (fgets(line, sizeof(line), f) && s_entry_count < CONFIG_MAX_ENTRIES) {
        char *trimmed = trim(line);
        if (trimmed[0] == '\0' || trimmed[0] == ';' || trimmed[0] == '#') continue;

        if (trimmed[0] == '[') {
            char *end = strchr(trimmed, ']');
            if (end) {
                *end = '\0';
                strncpy(current_section, trimmed + 1, CONFIG_MAX_LEN - 1);
            }
            continue;
        }

        char *eq = strchr(trimmed, '=');
        if (!eq) continue;
        *eq = '\0';
        char *key = trim(trimmed);
        char *value = trim(eq + 1);

        ConfigEntry *e = &s_entries[s_entry_count++];
        strncpy(e->section, current_section, CONFIG_MAX_LEN - 1);
        strncpy(e->key, key, CONFIG_MAX_LEN - 1);
        strncpy(e->value, value, CONFIG_MAX_LEN - 1);
    }

    fclose(f);
    return 0;
}

const char *config_get(const char *section, const char *key, const char *default_value) {
    for (int i = 0; i < s_entry_count; i++) {
        if (strcmp(s_entries[i].section, section) == 0 &&
            strcmp(s_entries[i].key, key) == 0) {
            return s_entries[i].value;
        }
    }
    return default_value;
}

int config_get_int(const char *section, const char *key, int default_value) {
    const char *v = config_get(section, key, NULL);
    if (!v) return default_value;
    return atoi(v);
}

void config_print_all(void) {
    const char *last_section = "";
    for (int i = 0; i < s_entry_count; i++) {
        if (strcmp(last_section, s_entries[i].section) != 0) {
            printf("[%s]\n", s_entries[i].section);
            last_section = s_entries[i].section;
        }
        printf("  %s = %s\n", s_entries[i].key, s_entries[i].value);
    }
}
