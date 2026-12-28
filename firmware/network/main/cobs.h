#pragma once
#include <stddef.h>
#include <stdint.h>
/* Returns encoded length excluding delimiter, or zero on error. Buffers must not overlap. */
static inline size_t nous_cobs_encode(const uint8_t *in,size_t n,uint8_t *out,size_t cap) {
    if(!out || (!in && n) || !cap) return 0;
    size_t w=1, mark=0; uint8_t code=1;
    for(size_t i=0;i<n;i++) {
        if(in[i]==0) {
            out[mark]=code; if(w>=cap) return 0; mark=w++; code=1;
        } else {
            if(w>=cap) return 0;
            out[w++]=in[i];
            if(++code==255) { out[mark]=code; if(w>=cap) return 0; mark=w++; code=1; }
        }
    }
    out[mark]=code; return w;
}
/* Returns 1 on success (including empty decoded payload). */
static inline int nous_cobs_decode(const uint8_t *in,size_t n,uint8_t *out,size_t cap,size_t *len) {
    if(!len) return 0;
    *len=0;
    if(!in || !out || !n) return 0;
    size_t r=0,w=0;
    while(r<n) {
        uint8_t code=in[r++];
        if(!code || (size_t)(code-1)>n-r || (size_t)(code-1)>cap-w) return 0;
        for(unsigned i=1;i<code;i++) { if(!in[r]) return 0; out[w++]=in[r++]; }
        if(code!=255 && r<n) { if(w>=cap) return 0; out[w++]=0; }
    }
    *len=w; return 1;
}
