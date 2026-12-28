#include <assert.h>
#include "../include/indicator_policy.h"
int main(void){
 health_t h[4]={OK,OK,OK,OK};
 indicators_t a=indicator_policy(false,h,NET_ONLINE,CAL_VALID,0);
 assert(!a.sensor.g&&!a.network.g&&!a.calibration.g);
 a=indicator_policy(true,h,NET_ONLINE,CAL_VALID,0);
 assert(a.sensor.g&&a.network.g&&a.calibration.g);
 h[2]=FAILED;
 a=indicator_policy(true,h,NET_OFFLINE,CAL_RUNNING,500);
 assert(a.sensor.r&&!a.sensor.g&&a.network.r&&a.calibration.b);
 a=indicator_policy(false,h,NET_OFFLINE,CAL_RUNNING,500);
 assert(!a.sensor.r&&!a.network.r&&!a.calibration.b);
 return 0;
}
