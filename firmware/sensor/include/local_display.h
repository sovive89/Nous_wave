#pragma once
#include <stdio.h>
#include "indicator_policy.h"
#include "board_contract.h"
static inline const char *channel_label(health_t h){
 switch(h){case OK:return "OK";case DEGRADED:return "LOW";case FAILED:return "ERR";case TESTING:return "TST";default:return "?";}
}
static inline bool local_display_tick(const nous_board_io_t *io,unsigned address,const health_t h[4],network_t net,calibration_t cal,uint32_t ms){
 if(!io||!io->usb_session_active||!io->oled_power||!io->oled_lines||!io->rgb_write)return false;
 bool usb=io->usb_session_active();
 indicators_t v=indicator_policy(usb,h,net,cal,ms);
 bool ok=io->rgb_write(0,v.sensor.r,v.sensor.g,v.sensor.b);
 ok=io->rgb_write(1,v.network.r,v.network.g,v.network.b)&&ok;
 ok=io->rgb_write(2,v.calibration.r,v.calibration.g,v.calibration.b)&&ok;
 ok=io->oled_power(usb)&&ok;
 if(!usb)return ok;
 char lines[4][16]={0};
 snprintf(lines[0],16,"S%08X",address);
 snprintf(lines[1],16,"M1:%s M2:%s",channel_label(h[0]),channel_label(h[1]));
 snprintf(lines[2],16,"P1:%s P2:%s",channel_label(h[2]),channel_label(h[3]));
 snprintf(lines[3],16,"N:%s C:%s",net==NET_ONLINE?"OK":net==NET_OFFLINE?"ERR":net==NET_REGISTERING?"REG":net==NET_DEGRADED?"LOW":"?",cal==CAL_VALID?"OK":cal==CAL_RUNNING?"RUN":cal==CAL_INVALID?"ERR":cal==CAL_PENDING?"PEN":"?");
 return io->oled_lines(lines)&&ok;
}
