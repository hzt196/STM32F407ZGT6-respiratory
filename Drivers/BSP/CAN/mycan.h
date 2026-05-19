#ifndef _MYCAN_H
#define _MYCAN_H

#include "./SYSTEM/sys/sys.h"

#define CAN_RX_GPIO_PORT                GPIOA
#define CAN_RX_GPIO_PIN                 GPIO_PIN_11
#define CAN_RX_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)     /* PA口时钟使能 */

#define CAN_TX_GPIO_PORT                GPIOA
#define CAN_TX_GPIO_PIN                 GPIO_PIN_12
#define CAN_TX_GPIO_CLK_ENABLE()        do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)     /* PA口时钟使能 */





/******************************************************************************************/

/* CAN接收RX0中断使能 */
#define CAN_RX0_INT_ENABLE              CAN1_RX0_IRQHandler

/* 函数声明 */
uint8_t CAN_Rx_Msg(uint8_t fifox, uint32_t *id, uint8_t *ide, uint8_t *rtr, uint8_t *len, uint8_t *buf);                                     /* CAN接收数据, 查询 */
uint8_t CAN_Tx_Msg(uint32_t id,uint8_t ide, uint8_t rtr,uint8_t len,uint8_t *msg);    /* CAN发送数据 */
uint8_t can_init(uint32_t tsjw,uint32_t tbs2,uint32_t tbs1,uint16_t brp,uint32_t mode); /* CAN初始化 */
void HAL_CAN_TxMailbox0AbortCallback(CAN_HandleTypeDef *hcan);

uint8_t CAN_Send_Msg(uint8_t* msg,uint8_t len); //发送数据
uint8_t CAN_Receive_Msg(uint8_t *buf); //接收数据


#endif







