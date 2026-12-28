#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s_std.h"
#include "driver/uart.h"
#include "driver/i2c_master.h"
#include "esp_adc/adc_oneshot.h"
#include "led_strip.h"
#include "sdkconfig.h"
void app_main(void){
 ESP_LOGI("NOUS","Sensor firmware boot; board configuration required");
 /* Safe boot: no physical outputs until verified board mapping is supplied. */
 for(;;)vTaskDelay(pdMS_TO_TICKS(1000));
}
