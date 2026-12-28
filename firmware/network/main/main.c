#include <stdint.h>
#include <stdbool.h>
#include "driver/uart.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"

#define PORT UART_NUM_1
#define SIZE 8
#define POLL 1
#define ACK 2
static const char *TAG="nous_bus";
static uint16_t crc(const uint8_t *p, size_t n) {
    uint16_t c=0xffff;
    while(n--) { c^=*p++; for(int i=0;i<8;i++) c=(c&1)?(c>>1)^0xa001:c>>1; }
    return c;
}
static void send_frame(uint8_t dst,uint8_t src,uint8_t op,uint8_t seq) {
    uint8_t f[SIZE]={0xa5,0x5a,dst,src,op,seq,0,0};
    uint16_t c=crc(f,6); f[6]=c&255; f[7]=c>>8;
    uart_write_bytes(PORT,f,SIZE);
    uart_wait_tx_done(PORT,pdMS_TO_TICKS(100));
}
static bool receive(uint8_t *f, TickType_t timeout) {
    TickType_t start=xTaskGetTickCount(); unsigned n=0;
    while(xTaskGetTickCount()-start<timeout) {
        uint8_t b;
        if(uart_read_bytes(PORT,&b,1,1)!=1) continue;
        if(n==0 && b!=0xa5) continue;
        if(n==1 && b!=0x5a) { n=(b==0xa5)?1:0; continue; }
        f[n++]=b;
        if(n==SIZE) {
            if(crc(f,6)==(uint16_t)(f[6]|(f[7]<<8))) return true;
            n=0;
        }
    }
    return false;
}
void app_main(void) {
    uart_config_t cfg={.baud_rate=115200,.data_bits=UART_DATA_8_BITS,
        .parity=UART_PARITY_DISABLE,.stop_bits=UART_STOP_BITS_1,
        .flow_ctrl=UART_HW_FLOWCTRL_DISABLE,.source_clk=UART_SCLK_DEFAULT};
    ESP_ERROR_CHECK(uart_driver_install(PORT,512,0,0,NULL,0));
    ESP_ERROR_CHECK(uart_param_config(PORT,&cfg));
    ESP_ERROR_CHECK(uart_set_pin(PORT,CONFIG_NOUS_TX,CONFIG_NOUS_RX,CONFIG_NOUS_RTS,UART_PIN_NO_CHANGE));
    ESP_ERROR_CHECK(uart_set_mode(PORT,UART_MODE_RS485_HALF_DUPLEX));
    uint8_t f[SIZE];
#ifdef CONFIG_NOUS_MASTER
    uint8_t seq=0;
    bool online[33]={0};
    while(1) {
        for(uint8_t addr=1;addr<=32;addr++) {
            uart_flush_input(PORT);
            send_frame(addr,0,POLL,++seq);
            bool ok=receive(f,pdMS_TO_TICKS(100)) && f[2]==0 && f[3]==addr && f[4]==ACK && f[5]==seq;
            if(ok!=online[addr]) ESP_LOGI(TAG,"node %u %s",addr,ok?"online":"offline");
            online[addr]=ok;
            vTaskDelay(pdMS_TO_TICKS(10));
        }
    }
#else
    while(1) {
        if(receive(f,pdMS_TO_TICKS(500)) && f[2]==CONFIG_NOUS_ADDRESS && f[3]==0 && f[4]==POLL) {
            vTaskDelay(pdMS_TO_TICKS(10));
            send_frame(0,CONFIG_NOUS_ADDRESS,ACK,f[5]);
        }
    }
#endif
}
