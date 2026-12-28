#pragma once
enum { PZ1_GPIO=0,PZ2_GPIO=1,RS485_DE=2,MIC_BCLK=3,MIC_WS=4,OLED_SDA=5,OLED_SCL=6,MIC_DATA=7,RGB_GPIO=10,RS485_RX=20,RS485_TX=21 };
#define NOUS_OLED_ADDRESS 0x3c
#define NOUS_SAMPLE_RATE 16000
#define NOUS_BUS_BAUD 115200
/* GPIO2 is a strapping pin: external transceiver circuit must preserve boot level.
 * OLED controller/offset and board revision require physical confirmation. */
