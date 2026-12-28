#include <math.h>
#include "esp_log.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"
#include "peripheral_drivers.h"
#include "install_config.h"
#include "network_telemetry.h"
static const char *TAG="NOUS";
#ifdef CONFIG_NOUS_MIC_ENABLE
static int32_t samples[512];
static bool pin_ok(int p){return p>=0&&p<=21&&p!=18&&p!=19&&!(p>=12&&p<=17);}
static uint16_t rms_channel(unsigned ch,size_t n){
 double sum=0,sq=0;
 for(size_t i=0;i<n;i++){double x=samples[2*i+ch]/2147483648.0;sum+=x;sq+=x*x;}
 double m=sum/n;return (uint16_t)(65535.0*fmin(1.0,sqrt(fmax(0.0,sq/n-m*m))));
}
#endif
void app_main(void){
 esp_err_t e=nvs_flash_init();
 if(e!=ESP_OK){ESP_LOGE(TAG,"NVS unavailable: %s",esp_err_to_name(e));return;}
 nous_install_config_t config={0};
 bool provisioned=install_load(&config)==ESP_OK;
 ESP_LOGI(TAG,"Installation: %s",provisioned?"configured":"unconfigured");
#ifdef CONFIG_NOUS_MIC_ENABLE
 int a=CONFIG_NOUS_MIC_BCLK,b=CONFIG_NOUS_MIC_WS,c=CONFIG_NOUS_MIC_DIN;
 if(!pin_ok(a)||!pin_ok(b)||!pin_ok(c)||a==b||a==c||b==c){ESP_LOGE(TAG,"Invalid microphone pins");return;}
 i2s_chan_handle_t rx=NULL;
 e=nous_mics_init(&rx,a,b,c,16000);
 if(e){ESP_LOGE(TAG,"I2S init failed: %s",esp_err_to_name(e));return;}
 uint32_t sequence=0;
 for(;;){
 size_t bytes=0;e=nous_mics_read(rx,samples,256,&bytes,100);
 if(e==ESP_OK&&bytes==sizeof(samples)){
 nous_telemetry_t t={.revision=config.revision,.address=config.address,.sequence=++sequence,.monotonic_us=esp_timer_get_time(),.valid_mask=3};
 memcpy(t.installation_id,config.installation_id,16);
 t.rms[0]=rms_channel(0,256);t.rms[1]=rms_channel(1,256);
 uint8_t payload[NOUS_TELEMETRY_SIZE];
 if(provisioned&&nt_encode(&t,payload,sizeof(payload))){/* transport not enabled until authenticated session integration */}
 }
 memset(samples,0,sizeof(samples));
 if(e!=ESP_OK)vTaskDelay(pdMS_TO_TICKS(20));
 }
#else
 ESP_LOGW(TAG,"Physical acquisition disabled until wiring is verified");
 for(;;)vTaskDelay(pdMS_TO_TICKS(1000));
#endif
}
