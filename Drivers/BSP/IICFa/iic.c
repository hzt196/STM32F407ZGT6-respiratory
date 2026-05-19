#include "./BSP/IICFa/iic.h"
#include "./SYSTEM/delay/delay.h"
#include "stm32f4xx.h"


uint16_t flow_sensor_read(void)
{
    uint8_t data[2];
	  uint16_t result;
    uint8_t i;
	  iic_init ();
    iic_start();                        /* 启动 I2C 通信 */
    iic_sendbyte(0xA1); 
	  for (i = 0; i < 2; i++)
    {
        data[i] = iic_readbyte();
        if (i < 1)
            iic_ack();
        else
            iic_nack();
    }
    iic_stop();
    // 将两个字节合并为一个 16 位的值
    result = ((uint16_t)data[0] << 8) | data[1];
    return result;
}
