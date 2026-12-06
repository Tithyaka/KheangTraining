#ifndef KHEANG_MENU_H
#define KHEANG_MENU_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    double recoil_scale;
    double speed_scale;
    uint32_t parachute_delay_ms;
} KMSettings;

/* These functions operate solely on private demo settings. */
KMSettings km_get_settings(void);
int km_set_recoil_scale(double value);
int km_set_speed_scale(double value);
int km_set_parachute_delay(uint32_t milliseconds);
void km_reset_settings(void);

#ifdef __cplusplus
}
#endif
#endif
