#include "ota_manager.h"
#include "event_manager.h"
#include <string.h>
#include <stdio.h>

static OtaState s_state = OTA_IDLE;
static char s_pending_version[32];

void ota_manager_init(void) {
    s_state = OTA_IDLE;
    memset(s_pending_version, 0, sizeof(s_pending_version));
}

void ota_manager_start_update(const char *version) {
    if (s_state != OTA_IDLE && s_state != OTA_DONE && s_state != OTA_FAILED) {
        printf("[ota_manager] update already in progress\n");
        return;
    }
    strncpy(s_pending_version, version, sizeof(s_pending_version) - 1);
    s_state = OTA_DOWNLOADING;
    event_manager_publish(EVENT_OTA_UPDATE, s_pending_version, strlen(s_pending_version) + 1);
}

void ota_manager_tick(void) {
    switch (s_state) {
        case OTA_DOWNLOADING:
            s_state = OTA_VERIFYING;
            break;
        case OTA_VERIFYING:
            s_state = OTA_APPLYING;
            break;
        case OTA_APPLYING:
            s_state = OTA_DONE;
            break;
        default:
            break; /* IDLE, DONE, FAILED: nothing to advance */
    }

    if (s_state == OTA_DOWNLOADING || s_state == OTA_VERIFYING || s_state == OTA_APPLYING) {
        event_manager_publish(EVENT_OTA_UPDATE, s_pending_version, strlen(s_pending_version) + 1);
    }
}

OtaState ota_manager_get_state(void) {
    return s_state;
}

const char *ota_manager_state_str(OtaState state) {
    switch (state) {
        case OTA_IDLE:        return "IDLE";
        case OTA_DOWNLOADING: return "DOWNLOADING";
        case OTA_VERIFYING:   return "VERIFYING";
        case OTA_APPLYING:    return "APPLYING";
        case OTA_DONE:        return "DONE";
        case OTA_FAILED:      return "FAILED";
        default:              return "UNKNOWN";
    }
}
