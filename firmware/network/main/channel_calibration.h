#pragma once
#include <stdbool.h>
#include <math.h>
typedef struct {float gain; bool valid;} nous_calibration_t;
/* Reference and measured RMS must share units. Not an absolute SPL calibration by itself. */
static inline bool nous_calibrate(nous_calibration_t *c,float measured,float reference,bool clipped){
 if(!c||clipped||!isfinite(measured)||!isfinite(reference)||measured<=0||reference<=0)return false;
 float g=reference/measured;if(!isfinite(g)||g<=0)return false;
 c->gain=g;c->valid=true;return true;
}
