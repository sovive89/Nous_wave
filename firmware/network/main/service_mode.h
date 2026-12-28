#pragma once
#include <stdbool.h>
#include <stdint.h>
typedef enum { SERVICE_NORMAL, SERVICE_LOCKED, SERVICE_READY, SERVICE_CALIBRATING } service_state_t;
typedef struct { service_state_t state; uint64_t last_activity_ms; } service_mode_t;
#define SERVICE_TIMEOUT_MS 300000ULL
static inline void service_tick(service_mode_t *s, bool usb_data_session, uint64_t now) {
    if(!usb_data_session || (s->state!=SERVICE_NORMAL && (now<s->last_activity_ms || now-s->last_activity_ms>=SERVICE_TIMEOUT_MS))) {
        s->state=SERVICE_NORMAL; return;
    }
}
static inline void service_open(service_mode_t *s, bool usb_data_session, uint64_t now) {
    if(usb_data_session && s->state==SERVICE_NORMAL) { s->state=SERVICE_LOCKED; s->last_activity_ms=now; }
}
static inline bool service_authorize(service_mode_t *s, bool verified_by_auth_backend, uint64_t now) {
    if(s->state!=SERVICE_LOCKED || !verified_by_auth_backend) return false;
    s->state=SERVICE_READY; s->last_activity_ms=now; return true;
}
static inline bool service_calibrate(service_mode_t *s, uint64_t now) {
    if(s->state!=SERVICE_READY) return false;
    s->state=SERVICE_CALIBRATING; s->last_activity_ms=now; return true;
}
static inline void service_finish(service_mode_t *s, uint64_t now) {
    if(s->state==SERVICE_CALIBRATING) { s->state=SERVICE_READY; s->last_activity_ms=now; }
}
static inline bool service_indicators(const service_mode_t *s) { return s->state!=SERVICE_NORMAL; }
static inline bool service_privileged(const service_mode_t *s) { return s->state==SERVICE_READY; }
