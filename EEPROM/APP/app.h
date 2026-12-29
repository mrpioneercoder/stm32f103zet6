#ifndef __APP_H
#define __APP_H


#ifdef __cplusplus
extern "C"{
#endif
#include "BSP_USART.h"
#include "led.h"
#include "at24c02.h"

#define MAGIC 0x33
#define VERSION 0x01

/*#define CONFIG_ADDRESS 0x0

#define SAVE_CONFIG(conf_add,conf_len)  at24_write(CONFIG_ADDRESS,conf_add,conf_len)

#define LOAD_CONFIG(conf_add,conf_len) AT24_read_byte(CONFIG_ADDRESS,conf_add,conf_len)*/
typedef struct config
{
    uint8_t magic;
    uint8_t version;
    uint8_t ledname;
    uint8_t repeat_cnt;
    uint16_t delay_time;
    uint16_t start_time;
}config;
void appinit();
void apprun();
#ifdef __cplusplus
}
#endif

#endif