#pragma once
#include <stdint.h>
#include <stddef.h>
#include <math.h>
typedef struct { float rms,peak,mean; uint32_t clipped; } nous_features_t;
/* Normalized samples [-1,1]; no raw samples retained by this function. */
static inline int nous_features(const float *x,size_t n,nous_features_t *f) {
 if(!x||!n||!f||n>UINT32_MAX) return 0;
 double sum=0,sq=0; float peak=0; uint32_t clip=0;
 for(size_t i=0;i<n;i++){float v=x[i];if(!isfinite(v)||fabsf(v)>1)return 0;sum+=v;sq+=(double)v*v;if(fabsf(v)>peak)peak=fabsf(v);if(fabsf(v)>=0.99f)clip++;}
 double mean=sum/n; double var=sq/n-mean*mean;
 *f=(nous_features_t){sqrtf((float)(var>0?var:0)),peak,(float)mean,clip};return 1;
}
