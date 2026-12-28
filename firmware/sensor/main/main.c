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
#include "board_profile.h"
static const char *TAG="NOUS";
#ifdef CONFIG_NOUS_MIC_ENABLE
static int32_t samples[512];
typedef struct {double sum,sq;unsigned n;} stats_t;
static void add(stats_t *s,double x){s->sum+=x;s->sq+=x*x;s->n++;}
static uint16_t rms(stats_t s){if(!s.n)return 0;double m=s.sum/s.n;return (uint16_t)(65535*fmin(1,sqrt(fmax(0,s.sq/s.n-m*m))));}
static void piezo_task(void *arg){
 adc_oneshot_unit_handle_t adc=arg;
 for(;;){int v[2];stats_t s[2]={0};for(unsigned i=0;i<32;i++){
 if(nous_piezo_read(adc,ADC_CHANNEL_0,ADC_CHANNEL_1,v)==ESP_OK){add(&s[0],v[0]/4095.0);add(&s[1],v[1]/4095.0);}
 vTaskDelay(1);
 }
 /* Diagnostic acquisition only: tick timing is not suitable for vibration FFT. */
 ESP_LOGD(TAG,"Piezo diagnostic RMS %u %u",(unsigned)rms(s[0]),(unsigned)rms(s[1]));
 }
}
#endif
void app_main(void){
 esp_err_t e=nvs_flash_init();
 if(e!=ESP_OK){ESP_LOGE(TAG,"NVS unavailable: %s",esp_err_to_name(e));return;}
 nous_install_config_t config={0};
 bool provisioned=install_load(&config)==ESP_OK;
 ESP_LOGI(TAG,"Installation: %s",provisioned?"configured":"unconfigured");
#ifdef CONFIG_NOUS_MIC_ENABLE
 i2s_chan_handle_t rx=NULL;
 adc_oneshot_unit_handle_t adc=NULL;
 led_strip_handle_t leds=NULL;
 i2c_master_bus_handle_t bus=NULL;
 i2c_master_dev_handle_t oled=NULL;
 e=nous_leds_init(&leds,RGB_GPIO);if(e)ESP_LOGE(TAG,"LED init: %s",esp_err_to_name(e));
 e=nous_oled_bus_init(&bus,&oled,OLED_SDA,OLED_SCL,NOUS_OLED_ADDRESS);
 if(!e)e=nous_oled_power(oled,false);
 if(e)ESP_LOGE(TAG,"OLED init/off: %s",esp_err_to_name(e));
 e=nous_rs485_init(UART_NUM_1,RS485_TX,RS485_RX,RS485_DE,NOUS_BUS_BAUD);
 if(e)ESP_LOGE(TAG,"RS485 init: %s",esp_err_to_name(e));
 e=nous_piezo_init(&adc,ADC_CHANNEL_0,ADC_CHANNEL_1);
 if(!e){if(xTaskCreate(piezo_task,"piezo",3072,adc,3,NULL)!=pdPASS)ESP_LOGE(TAG,"Piezo task failed");}
 else ESP_LOGE(TAG,"ADC init: %s",esp_err_to_name(e));
 e=nous_mics_init(&rx,MIC_BCLK,MIC_WS,MIC_DATA,NOUS_SAMPLE_RATE);
 if(e){ESP_LOGE(TAG,"I2S init: %s",esp_err_to_name(e));return;}
 uint32_t sequence=0;
 for(;;){
 size_t bytes=0;e=nous_mics_read(rx,samples,256,&bytes,100);
 if(e==ESP_OK&&bytes==sizeof(samples)){
 stats_t s[2]={0};
 for(unsigned i=0;i<256;i++)for(unsigned ch=0;ch<2;ch++)add(&s[ch],samples[2*i+ch]/2147483648.0);
 nous_telemetry_t t={.revision=config.revision,.address=config.address,.sequence=++sequence,.monotonic_us=esp_timer_get_time(),.valid_mask=3};
 memcpy(t.installation_id,config.installation_id,16);
 t.rms[0]=rms(s[0]);t.rms[1]=rms(s[1]);
 uint8_t payload[NOUS_TELEMETRY_SIZE];
 if(provisioned&&nt_encode(&t,payload,sizeof(payload))){/* No transmission before authenticated transport is integrated. */}
 }
 memset(samples,0,sizeof(samples));
 if(e!=ESP_OK)vTaskDelay(pdMS_TO_TICKS(20));
 }
#else
 ESP_LOGW(TAG,"Physical peripherals disabled until electrical wiring is verified");
 for(;;)vTaskDelay(pdMS_TO_TICKS(1000));
#endif
}
