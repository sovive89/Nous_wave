#pragma once
#include <stdint.h>
#include <stddef.h>
#include "esp_err.h"
#include "driver/i2s_std.h"
#include "driver/uart.h"
#include "driver/i2c_master.h"
#include "esp_adc/adc_oneshot.h"
#include "led_strip.h"

static inline esp_err_t nous_mics_init(i2s_chan_handle_t *rx,int bclk,int ws,int din,uint32_t rate){
 i2s_chan_config_t c=I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0,I2S_ROLE_MASTER);
 esp_err_t e=i2s_new_channel(&c,NULL,rx);if(e)return e;
 i2s_std_config_t s={
 .clk_cfg=I2S_STD_CLK_DEFAULT_CONFIG(rate),
 .slot_cfg=I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT,I2S_SLOT_MODE_STEREO),
 .gpio_cfg={.mclk=I2S_GPIO_UNUSED,.bclk=bclk,.ws=ws,.dout=I2S_GPIO_UNUSED,.din=din}
 };
 e=i2s_channel_init_std_mode(*rx,&s);
 if(!e)e=i2s_channel_enable(*rx);
 if(e){i2s_del_channel(*rx);*rx=NULL;}
 return e;
}
static inline esp_err_t nous_mics_read(i2s_chan_handle_t rx,int32_t *interleaved,size_t frames,size_t *bytes,uint32_t timeout_ms){
 return i2s_channel_read(rx,interleaved,frames*2*sizeof(int32_t),bytes,timeout_ms);
}
static inline esp_err_t nous_piezo_init(adc_oneshot_unit_handle_t *adc,adc_channel_t a,adc_channel_t b){
 adc_oneshot_unit_init_cfg_t u={.unit_id=ADC_UNIT_1};
 esp_err_t e=adc_oneshot_new_unit(&u,adc);if(e)return e;
 adc_oneshot_chan_cfg_t c={.atten=ADC_ATTEN_DB_12,.bitwidth=ADC_BITWIDTH_DEFAULT};
 e=adc_oneshot_config_channel(*adc,a,&c);
 if(!e)e=adc_oneshot_config_channel(*adc,b,&c);
 if(e){adc_oneshot_del_unit(*adc);*adc=NULL;}
 return e;
}
static inline esp_err_t nous_piezo_read(adc_oneshot_unit_handle_t adc,adc_channel_t a,adc_channel_t b,int values[2]){
 esp_err_t e=adc_oneshot_read(adc,a,&values[0]);return e?e:adc_oneshot_read(adc,b,&values[1]);
}
static inline esp_err_t nous_rs485_init(uart_port_t port,int tx,int rx,int de,int baud){
 uart_config_t c={.baud_rate=baud,.data_bits=UART_DATA_8_BITS,.parity=UART_PARITY_DISABLE,.stop_bits=UART_STOP_BITS_1,.flow_ctrl=UART_HW_FLOWCTRL_DISABLE,.source_clk=UART_SCLK_DEFAULT};
 esp_err_t e=uart_driver_install(port,1024,0,0,NULL,0);if(e)return e;
 e=uart_param_config(port,&c);
 if(!e)e=uart_set_pin(port,tx,rx,de,UART_PIN_NO_CHANGE);
 if(!e)e=uart_set_mode(port,UART_MODE_RS485_HALF_DUPLEX);
 if(e)uart_driver_delete(port);
 return e;
}
static inline esp_err_t nous_leds_init(led_strip_handle_t *strip,int pin){
 led_strip_config_t c={.strip_gpio_num=pin,.max_leds=3};
 led_strip_rmt_config_t r={.resolution_hz=10000000};
 esp_err_t e=led_strip_new_rmt_device(&c,&r,strip);
 if(!e)e=led_strip_clear(*strip);
 return e;
}
static inline esp_err_t nous_led_write(led_strip_handle_t strip,unsigned i,uint8_t r,uint8_t g,uint8_t b){
 if(i>=3)return ESP_ERR_INVALID_ARG;
 esp_err_t e=led_strip_set_pixel(strip,i,r,g,b);return e?e:led_strip_refresh(strip);
}
static inline esp_err_t nous_oled_bus_init(i2c_master_bus_handle_t *bus,i2c_master_dev_handle_t *dev,int sda,int scl,uint8_t address){
 i2c_master_bus_config_t c={.i2c_port=I2C_NUM_0,.sda_io_num=sda,.scl_io_num=scl,.clk_source=I2C_CLK_SRC_DEFAULT,.glitch_ignore_cnt=7,.flags.enable_internal_pullup=true};
 esp_err_t e=i2c_new_master_bus(&c,bus);if(e)return e;
 i2c_device_config_t d={.dev_addr_length=I2C_ADDR_BIT_LEN_7,.device_address=address,.scl_speed_hz=100000};
 e=i2c_master_bus_add_device(*bus,&d,dev);
 if(e){i2c_del_master_bus(*bus);*bus=NULL;}
 return e;
}
static inline esp_err_t nous_oled_power(i2c_master_dev_handle_t dev,bool on){
 uint8_t command[2]={0x00,on?0xaf:0xae};
 return i2c_master_transmit(dev,command,sizeof(command),100);
}
