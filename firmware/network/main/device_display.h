#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

typedef enum { VIEW_NORMAL, VIEW_DIAGNOSTIC, VIEW_CALIBRATION, VIEW_BUS } display_view_t;
typedef enum { HEALTH_UNKNOWN, HEALTH_OK, HEALTH_DEGRADED, HEALTH_FAILED } health_t;
typedef struct {
    uint32_t address, crc_errors;
    health_t channel[4];
    bool bus_online, authenticated, calibrating, critical;
    uint8_t calibration_channel, progress;
} display_status_t;
static inline const char *health_label(health_t h) {
    switch(h) { case HEALTH_OK:return "OK"; case HEALTH_DEGRADED:return "WARN"; case HEALTH_FAILED:return "ERR"; default:return "?"; }
}
static inline display_view_t display_priority(const display_status_t *s, display_view_t requested) {
    if(s->critical) return VIEW_DIAGNOSTIC;
    for(unsigned i=0;i<4;i++) if(s->channel[i]==HEALTH_FAILED) return VIEW_DIAGNOSTIC;
    if(s->calibrating) return VIEW_CALIBRATION;
    if(!s->bus_online || !s->authenticated) return VIEW_BUS;
    return requested;
}
static inline void display_lines(const display_status_t *s, display_view_t requested, char out[4][24]) {
    switch(display_priority(s,requested)) {
    case VIEW_DIAGNOSTIC:
        for(unsigned i=0;i<4;i++) snprintf(out[i],24,"%s%u: %s",i<2?"MIC":"PZT",i%2+1,health_label(s->channel[i]));
        break;
    case VIEW_CALIBRATION:
        snprintf(out[0],24,"CAL: CH %u",s->calibration_channel);
        snprintf(out[1],24,"PROG: %u%%",s->progress>100?100:s->progress);
        snprintf(out[2],24,"MAINTENANCE");
        snprintf(out[3],24,"WAIT");
        break;
    case VIEW_BUS:
        snprintf(out[0],24,"ID:%lu",(unsigned long)s->address);
        snprintf(out[1],24,"BUS: %s",s->bus_online?"OK":"OFF");
        snprintf(out[2],24,"AUTH: %s",s->authenticated?"OK":"NO");
        snprintf(out[3],24,"CRC:%lu",(unsigned long)s->crc_errors);
        break;
    default: {
        unsigned ok=0;
        for(unsigned i=0;i<4;i++) ok+=s->channel[i]==HEALTH_OK;
        snprintf(out[0],24,"ID:%lu",(unsigned long)s->address);
        snprintf(out[1],24,"BUS: OK");
        snprintf(out[2],24,"SENS: %u/4",ok);
        snprintf(out[3],24,"STATUS: %s",ok==4?"OK":"CHECK");
        break;
    }}
}
