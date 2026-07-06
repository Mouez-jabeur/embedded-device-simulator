#ifndef OTA_MANAGER_H
#define OTA_MANAGER_H

typedef enum {
    OTA_IDLE = 0,
    OTA_DOWNLOADING,
    OTA_VERIFYING,
    OTA_APPLYING,
    OTA_DONE,
    OTA_FAILED
} OtaState;

void ota_manager_init(void);

/* Kicks off a simulated OTA update; state advances one step per
 * call to ota_manager_tick() (wire this to the scheduler or CLI). */
void ota_manager_start_update(const char *version);
void ota_manager_tick(void);

OtaState ota_manager_get_state(void);
const char *ota_manager_state_str(OtaState state);

#endif /* OTA_MANAGER_H */
