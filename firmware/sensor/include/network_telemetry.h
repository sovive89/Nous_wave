#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#define NOUS_TELEMETRY_SIZE 49
typedef struct {
 uint8_t installation_id[16];
 uint32_t revision,address,sequence;
 uint64_t monotonic_us;
 uint16_t rms[4];
 uint8_t valid_mask;
} nous_telemetry_t;
static inline void nt_put(uint8_t *p,uint64_t v,unsigned n){for(unsigned i=0;i<n;i++)p[i]=(uint8_t)(v>>(8*i));}
static inline bool nt_encode(const nous_telemetry_t *t,uint8_t *out,size_t capacity){
 if(!t||!out||capacity<NOUS_TELEMETRY_SIZE||!t->revision||!t->address||(t->valid_mask&0xf0))return false;
 out[0]=1;memcpy(out+1,t->installation_id,16);
 nt_put(out+17,t->revision,4);nt_put(out+21,t->address,4);nt_put(out+25,t->sequence,4);
 nt_put(out+29,t->monotonic_us,8);
 for(unsigned i=0;i<4;i++)nt_put(out+37+2*i,t->rms[i],2);
 out[45]=t->valid_mask;out[46]=0;out[47]=0;out[48]=0;
 return true;
}
/* Payload only. Must be enclosed in authenticated encrypted session framing.
 * RMS values are normalized Q0.16, not calibrated SPL.
 * Timestamp is local monotonic time, not synchronized wall time. */
