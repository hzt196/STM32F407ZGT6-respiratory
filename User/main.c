#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"

#include "./BSP/SRAM/sram.h"
#include "./MALLOC/malloc.h"
#include "stm32f4xx_hal_conf.h"
#include "lwip_comm.h"
#include "lwipopts.h"
#include "tcpserver.h"

#include "./BSP/spi/spi.h"
#include "./BSP/mpu9250/mpu9250.h"
#include "./BSP/Imux/Imux.h"
#include "./BSP/tim/tim.h"
#include "./BSP/CAN/mycan.h"
#include "./BSP/ADD7606/AD7606.h"
#include "./BSP/IIC/bsp_iic.h"
#include "./BSP/ADC/adc.h"
#include "./BSP/IICFa/iic.h"

#define CH_COUNT 16 
#define CACHE_SIZE 10  
struct Vector3i  raw_acc_1,raw_gyro_1,raw_mag_1;
struct Vector3f  acc_1,gyro_1,mag_1;
struct Vector3f  out_acc_1,out_gyro_1,out_mag_1;
struct Vector3f  gyro_rad_1,gyro_deg_1;
conf_t conf_1;


struct Vector3i  raw_acc,raw_gyro,raw_mag;
struct Vector3f  acc,gyro,mag;
struct Vector3f  out_acc,out_gyro,out_mag;
struct Vector3f  gyro_rad,gyro_deg;
conf_t conf;

uint16_t count=0;

float AD[150] = {0};  // ad
float ENCONDER[150] = {0};   //bianmaqi

struct Frame{
	float fdata[CH_COUNT];
	unsigned char tail[4];
};

struct Frame frame;
uint8_t cache_index = 0;


uint8_t d=0;
uint32_t elapsed_time = 0;
#define MAX_TIME 3

extern uint8_t accID,magID;
extern uint8_t magCntl;
uint8_t q = 0;

struct _out_angle out_angle_1;
struct _out_angle out_angle;

int16_t ax,ay,az,gx,gy,gz,mx,my,mz;
float rr,pp,yy;
uint8_t frame_index = 0;  // 当前缓存的索引


int main(void)
{
	  frame.tail[0]=0x00;
	  frame.tail[1]=0x00;
	  frame.tail[2]=0x80;
	  frame.tail[3]=0x7f;
	
	  uint8_t dis_buf[40];
      int16_t DB_data[8] = {0};
      uint8_t  temp;
		
      uint8_t data[8]={0x04,0x01,0x01, 0x00,0x00,0x00,0x00};
      uint32_t can_id = 0x01;
      uint8_t res;
      uint8_t canbuf[8];
	  uint32_t p = 0;
		
    HAL_Init();                         
    sys_stm32_clock_init(336, 8, 2, 7); 
    delay_init(168);                    
    usart_init(115200);                 
    sram_init();                        
    my_mem_init(SRAMIN);               
    my_mem_init(SRAMEX);           
    my_mem_init(SRAMCCM);
//    //IIC
//    uint16_t raw_data;
//    float flow_rate;                                
//    //ADnei
//    //uint16_t adcx;
//    float breathrate;
    float A;
    float B; 	  


//	
    while (lwip_comm_init() != 0)
    {
        delay_ms(500);
    }
    while (!ethernet_read_phy(PHY_SR))
    {
    }
	  can_init(CAN_SJW_1TQ, CAN_BS2_6TQ, CAN_BS1_7TQ, 3, CAN_MODE_NORMAL);
    AD7606_Init();
//		iic_init();    /* 初始化 I2C */
		//adc_init();
    MX_GPIO_Init();
    SPI2_Init();
    Init_MPU9250_1();
    Do_ACC_GYRO_Offset_1();
    Do_MAG_Offset_1();
	  stateInit_1();
	
	SPI1_Init();
    Init_MPU9250();
    Do_ACC_GYRO_Offset();
    Do_MAG_Offset();
	  stateInit();
	
	
//		
		TCP_Server_Init();
		
		while (client_pcb == NULL)
		{
			delay_ms(500);
		}
//
		MX_USART1_UART_Init();
		MX_TIM3_Init();
		MX_TIM4_Init();

		
		while(1){
			
			if(d == 1)
			{
			d=0;
			lwip_periodic_handle();
				
	       

		  uint32_t send_ticks = __HAL_TIM_GET_COUNTER(&htim4);
			AD7606_StartConvst();
      temp = HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5);
					
       while((temp == 1))	// 读取BUSY的状态，为低电平表示电平转换结束，可以读取数据 
        {
            temp = HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5);
        }
	     AD7606_ReadData(DB_data);
				
			uint32_t receive_ticks = __HAL_TIM_GET_COUNTER(&htim4);
				
			float flow_voltage = DB_data[1] * (5000.0/32768) / 1000.0; // 转换为伏特
			float flow_rate;
			if(flow_voltage <= 0.500) {
				flow_rate = -250.0;
			} else if(flow_voltage >= 4.500) {
				flow_rate = 250.0;
			} else {
				// 线性映射：电压0.5-4.5V映射到流量-250到+250 SLPM
				// 0.5V对应-250 SLPM, 2.5V对应0 SLPM, 4.5V对应+250 SLPM
				// 斜率计算：500/(4.5-0.5) = 125
				flow_rate = (flow_voltage - 2.500) * 125.0 + 2.3;  // 添加2.3的零点补偿
			}
			frame.fdata[0] = flow_rate;
			
			frame.fdata[1] = DB_data[2]*(5000.0/32768);//绷带
			frame.fdata[2] = DB_data[3]*(5000.0/32768);//绷带
			   
			float pressure_voltage = DB_data[4] * (5000.0/32768) / 1000.0; // 使用与流量相同的转换方式
			float pressure;
			
			if(pressure_voltage <= 0.500) {
				pressure = -100.0;  // 最小压力 -100 cmH2O
			} else if(pressure_voltage >= 4.500) {
				pressure = 100.0;  // 最大压力 100 cmH2O
			} else {
				// 线性映射：电压0.5-4.5V映射到压力-100到+100 cmH2O
				// 2.5V对应0 cmH2O
				pressure = (pressure_voltage - 2.5) * 50.0;  // 斜率 = 200/4 = 50
			}
			
			frame.fdata[15] = pressure;

			READ_MPU9250_1();
			sensor_data_prepare_1();
			IMUupdate_1(gyro_rad_1.x, gyro_rad_1.y, gyro_rad_1.z, out_acc_1.x, out_acc_1.y, out_acc_1.z);
			Get_Eulerian_Angle_1(&out_angle_1);
			frame.fdata[3] = out_acc_1.x;
			frame.fdata[4] = out_acc_1.y;
			frame.fdata[5] = out_acc_1.z;
			frame.fdata[6] = out_gyro_1.x;
			frame.fdata[7] = out_gyro_1.y;
			frame.fdata[8] = out_gyro_1.z;
		
	  READ_MPU9250();
      sensor_data_prepare();
      IMUupdate(gyro_rad.x, gyro_rad.y, gyro_rad.z, out_acc.x, out_acc.y, out_acc.z);
      Get_Eulerian_Angle(&out_angle);
			frame.fdata[9] = out_acc.x;
			frame.fdata[10] = out_acc.y;
			frame.fdata[11] = out_acc.z;
			frame.fdata[12] = out_gyro.x;
			frame.fdata[13] = out_gyro.y;
			frame.fdata[14] = out_gyro.z;
		
		
		
			uint32_t time_diff_us;
      if (receive_ticks >= send_ticks) {
          time_diff_us = receive_ticks - send_ticks;
      } else {
          time_diff_us = (0xFFFF - send_ticks) + receive_ticks + 1;
      }
		//  frame.fdata[9] = (float)time_diff_us;
		
			
             
			//printf("%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\n",acc.x,acc.y,acc.z,gyro.x,gyro.y,gyro.z);
	    client_send((uint8_t*)&frame,sizeof(frame));
			
            //printf("FLOW: %.3fL/min,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\n",flow_rate,acc.x,acc.y,acc.z,gyro.x,gyro.y,gyro.z,breathrate);
		}
	}
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef* htim)
{
    static uint32_t counter = 0;
    if (htim->Instance == TIM3)
    {
     d = 1;        // 给d置1
    }
}

void Error_Handler(void)
	
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}



