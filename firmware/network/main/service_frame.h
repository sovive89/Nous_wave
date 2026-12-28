#pragma once
#include "cobs.h"
#define NOUS_SERVICE_MAX_PAYLOAD 512u
#define NOUS_SERVICE_RAW_MAX 522u
#define NOUS_SERVICE_ENCODED_MAX 525u
typedef struct { uint8_t opcode; uint32_t request_id; uint16_t length; uint8_t payload[NOUS_SERVICE_MAX_PAYLOAD]; } nous_service_frame_t;
static inline uint16_t nous_service_crc(const uint8_t *p,size_t n) {
    uint16_t c=0xffff;
    while(n--) { c^=*p++; for(unsigned i=0;i<8;i++) c=(c&1)?(c>>1)^0xa001:c>>1; }
    return c;
}
static inline int nous_service_parse(const uint8_t *encoded,size_t n,nous_service_frame_t *f) {
    uint8_t raw[NOUS_SERVICE_RAW_MAX]; size_t len;
    if(!f || n>NOUS_SERVICE_ENCODED_MAX || !nous_cobs_decode(encoded,n,raw,sizeof raw,&len) || len<10 || raw[0]!=1) return 0;
    uint16_t size=(uint16_t)(raw[6]|((uint16_t)raw[7]<<8));
    if(size>NOUS_SERVICE_MAX_PAYLOAD || len!=(size_t)size+10) return 0;
    if(nous_service_crc(raw,len-2)!=(uint16_t)(raw[len-2]|((uint16_t)raw[len-1]<<8))) return 0;
    f->opcode=raw[1]; f->request_id=(uint32_t)raw[2]|((uint32_t)raw[3]<<8)|((uint32_t)raw[4]<<16)|((uint32_t)raw[5]<<24);
    f->length=size; for(size_t i=0;i<size;i++) f->payload[i]=raw[8+i];
    return 1;
}
/* Parsing is not authentication. Never dispatch privileged commands on CRC alone. */
