#ifndef __IIC_H__
#define __IIC_H__
#include "./SYSTEM/sys/sys.h"
void iic_init(void);
void iic_start(void);
void iic_stop(void);
void iic_ack(void);
void iic_nack(void);
void iic_sendbyte(uint8_t _ucByte);
uint8_t iic_readbyte(void);
uint16_t flow_sensor_read(void);


#endif
