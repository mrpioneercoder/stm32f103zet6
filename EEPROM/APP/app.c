#include "app.h"
config gconfig;
static void print_date()
{
    printf("config.magic0x%x\n",gconfig.magic);
    printf("config.version0x%x\n",gconfig.version);
    printf("config.ledname%d\n",gconfig.ledname);
    printf("config.repeat_cnt%d\n",gconfig.repeat_cnt);
    printf("config.delay_time%d\n",gconfig.delay_time);
    printf("config.start_time%d\n",gconfig.start_time);
}

static int request_input(const char*message)
{
printf(">>%s\n",message);
int date=0;
if(scanf("%d",&date)==1)
{
    return date;
}
else
{
    printf("输入无效，请重新尝试\n");
    request_input(message);
    return EOF;
}
 }
void appinit() 
{
uint8_t choice=request_input("1.重新配置参数.2.保持原参数");
if(choice==1)
{
gconfig.magic=MAGIC;
gconfig.version=VERSION;
gconfig.ledname=(uint8_t)request_input("step1:选择led灯，1~4");
gconfig.repeat_cnt=(uint8_t)request_input("step2:闪灯次数,0~255");
gconfig.delay_time=(uint16_t)request_input("step3:设置闪灯间隔");
gconfig.start_time=(uint16_t)request_input("step4:设置初始时间");
print_date();
SAVE_CONFIG(&gconfig,sizeof(gconfig))  ;
}
else if(choice==2)
{
 //AT24_read_byte(&gconfig,sizeof(gconfig));
LOAD_CONFIG(&gconfig,sizeof(gconfig)) ; print_date();
}
else{
printf("输入错误，请重新尝试\n");
appinit();
}

}

void apprun()
{
if(gconfig.magic==MAGIC&&gconfig.version==VERSION)
{
    printf(">>%d ms后开始闪灯\n",gconfig.start_time);
    HAL_Delay(gconfig.start_time);
    printf(">>开始闪灯\n");

    BSP_LED_BLINK((led_t)gconfig.ledname,gconfig.repeat_cnt,gconfig.delay_time);
 
}
}