#pragma once
#include <stdbool.h>
#include <stdint.h>
typedef enum { UNKNOWN, OK, DEGRADED, FAILED, TESTING } health_t;
typedef enum { NET_UNKNOWN, NET_ONLINE, NET_DEGRADED, NET_OFFLINE, NET_REGISTERING } network_t;
typedef enum { CAL_UNKNOWN, CAL_VALID, CAL_PENDING, CAL_INVALID, CAL_RUNNING } calibration_t;
typedef struct { uint8_t r,g,b; } rgb_t;
typedef struct { rgb_t sensor,network,calibration; } indicators_t;
static inline rgb_t rgb(uint8_t r,uint8_t g,uint8_t b){return (rgb_t){r,g,b};}
static inline indicators_t indicator_policy(bool usb, const health_t channels[4], network_t net, calibration_t cal, uint32_t ms){
 indicators_t out={0}; if(!usb)return out;
 rgb_t green=rgb(0,64,0),yellow=rgb(64,40,0),red=rgb(64,0,0),off=rgb(0,0,0);
 rgb_t white=(ms%2000<250)?rgb(32,32,32):off;
 rgb_t blue=(ms%500<250)?rgb(0,0,64):off;
 uint32_t phase=ms%2000; uint8_t pulse=8+(phase<1000?phase:2000-phase)*56/1000;
 health_t h=OK;
 for(int i=0;i<4;i++){if(channels[i]==FAILED){h=FAILED;break;} if(channels[i]==DEGRADED)h=DEGRADED;else if(channels[i]==TESTING&&h!=DEGRADED)h=TESTING;else if(channels[i]==UNKNOWN&&h==OK)h=UNKNOWN;}
 out.sensor=h==FAILED?red:h==DEGRADED?yellow:h==TESTING?blue:h==OK?green:white;
 out.network=net==NET_ONLINE?green:net==NET_DEGRADED?yellow:net==NET_OFFLINE?red:net==NET_REGISTERING?blue:white;
 out.calibration=cal==CAL_VALID?green:cal==CAL_PENDING?yellow:cal==CAL_INVALID?red:cal==CAL_RUNNING?rgb(pulse,0,pulse):white;
 return out;
}
