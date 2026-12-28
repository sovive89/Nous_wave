#pragma once
#include <stdint.h>
#include <stdbool.h>
typedef struct { uint64_t tx,rx; bool active; } nous_counter_t;
/* Initialize only after fresh directional keys have been established. */
static inline bool nous_next_nonce(nous_counter_t *s,uint8_t nonce[12]){
 if(!s->active||s->tx==UINT64_MAX)return false;
 uint64_t v=++s->tx;for(int i=0;i<4;i++)nonce[i]=0;
 for(int i=0;i<8;i++)nonce[4+i]=(uint8_t)(v>>(56-8*i));return true;
}
static inline bool nous_rx_candidate(const nous_counter_t *s,uint64_t v){return s->active&&v>s->rx;}
/* Call only after successful GCM authentication, under serialized access. */
static inline bool nous_rx_commit(nous_counter_t *s,uint64_t v){if(!nous_rx_candidate(s,v))return false;s->rx=v;return true;}
