

#include "./BSP/spi/spi.h"



// 全局 SPI_HandleTypeDef 句柄
SPI_HandleTypeDef hspi2;

/**
  * @brief  初始化 SPI1 (基于 HAL 库)
  *         对应管脚示例： 
  *           PB3  -> SPI1_SCK    pb13 
  *           PB4  -> SPI1_MISO   pb14 
  *           PB5  -> SPI1_MOSI   pb15
  *           PB6  -> CS (用户自定义)
  *           PB7  -> 其他输出
  *           PB14 -> 其他输出
  * @retval None
  */
void SPI2_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* 1. 使能相关时钟 */
  __HAL_RCC_GPIOB_CLK_ENABLE();  
  __HAL_RCC_SPI2_CLK_ENABLE(); 

  /* 2. 配置片选脚 (这里示例为 PB1) */
  GPIO_InitStruct.Pin   = GPIO_PIN_1;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  // 片选拉高（不选中）
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);

//  /* 3. 配置 SPI SCK / MISO / MOSI 引脚: PB3 / PB4 / PB5 (AF5) */
//  GPIO_InitStruct.Pin       = GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
//  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
//  GPIO_InitStruct.Pull      = GPIO_PULLUP;
//  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
//  GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
//  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  
  
   
 /* 3. 配置 SPI SCK  引脚: PB3 */
  GPIO_InitStruct.Pin       = GPIO_PIN_10;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_PULLUP;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct); 
  
  /* 4. 配置 SPI  MISO / MOSI 引脚:  PC2/ PC3 (AF5) */
  GPIO_InitStruct.Pin       =  GPIO_PIN_2 | GPIO_PIN_3;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_PULLUP;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
  
  
  

  /* 4. 配置其他可能需要的输出脚 (这里对应原代码的 PB7, PB14) */
//  GPIO_InitStruct.Pin   = GPIO_PIN_7;
//  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
//  GPIO_InitStruct.Pull  = GPIO_PULLUP;
//  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
//  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
//  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);

//  GPIO_InitStruct.Pin   = GPIO_PIN_14;
//  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
//  GPIO_InitStruct.Pull  = GPIO_PULLUP;
//  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
//  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
//  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);

  /* 5. 配置 SPI1 参数 */
  hspi2.Instance               = SPI2;
  hspi2.Init.Mode              = SPI_MODE_MASTER;                         // 主机模式
  hspi2.Init.Direction         = SPI_DIRECTION_2LINES;                   // 全双工
  hspi2.Init.DataSize          = SPI_DATASIZE_8BIT;                      // 8位帧结构
  hspi2.Init.CLKPolarity       = SPI_POLARITY_HIGH;                      // 空闲时SCK为高
  hspi2.Init.CLKPhase          = SPI_PHASE_2EDGE;                        // 第二个沿采样
  hspi2.Init.NSS               = SPI_NSS_SOFT;                           // 软件管理 NSS
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;                // 预分频
  hspi2.Init.FirstBit          = SPI_FIRSTBIT_MSB;                       // 高位在前
  hspi2.Init.TIMode            = SPI_TIMODE_DISABLE;                     // 关闭 TI 模式
  hspi2.Init.CRCCalculation    = SPI_CRCCALCULATION_DISABLE;             // 不使用 CRC
  hspi2.Init.CRCPolynomial     = 7;                                      // CRC 多项式(若启用)
  /* 若需要支持 NSS 硬件管理，可修改相关设置 */

  /* 6. 初始化 SPI 外设 */
//  if (HAL_SPI_Init(&hspi1) != HAL_OK)
//  {
//    // 用户可在此添加报错处理
//    Error_Handler();
//  }
  HAL_SPI_Init(&hspi2);

//  __HAL_SPI_ENABLE(&hspi1);
}

/**
  * @brief  使用 SPI1 同时发送并接收一个字节
  * @param  TxData: 要发送的字节
  * @retval 接收到的字节
  */
uint8_t SPI2_ReadWriteByte(uint8_t TxData)
{
  uint8_t RxData = 0;
  if (HAL_SPI_TransmitReceive(&hspi2, &TxData, &RxData, 1, 10) != HAL_OK)
  {
    // 用户可在此添加报错处理或超时处理
    // 可返回一个默认值，如 0xFF
  }
  return RxData;
}

/**
  * @brief  SPI 写一个寄存器
  */
void SPI2_ByteWrite(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t data)
{
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_RESET);   // CS 拉低
  SPI2_ReadWriteByte(regAddr);
  SPI2_ReadWriteByte(data);
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_SET);     // CS 拉高
}

/**
  * @brief  SPI 读一个寄存器
  */
uint8_t SPI2_ByteRead(uint16_t GPIO_Pin_CS, uint8_t regAddr)
{
  uint8_t regVal;
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_RESET);
  SPI2_ReadWriteByte(regAddr | 0x80);  // 读标记(根据实际器件要求或许不同)
  regVal = SPI2_ReadWriteByte(0xFF);   // 读数据
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_SET);
  return regVal;
}

/**
  * @brief  SPI 连续写
  */
void SPI2_BufferWrite(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t *pBuffer, uint16_t NumByteToWrite)
{
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_RESET);
  SPI2_ReadWriteByte(regAddr); // 写寄存器地址
  // 直接发送数据
  if (HAL_SPI_Transmit(&hspi2, pBuffer, NumByteToWrite, 50) != HAL_OK)
  {
    // 用户可在此添加超时处理
  }
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_SET);
}

/**
  * @brief  SPI 连续读
  */
void SPI2_BufferRead(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t *pBuffer, uint16_t NumByteToRead)
{
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_RESET);
  SPI2_ReadWriteByte(regAddr | 0x80); // 读标记
  // 直接接收数据
  if (HAL_SPI_Receive(&hspi2, pBuffer, NumByteToRead, 50) != HAL_OK)
  {
    // 用户可在此添加超时处理
  }
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_SET);
}



SPI_HandleTypeDef hspi1;

/**
  * @brief  初始化 SPI1 (基于 HAL 库)
  *         对应管脚示例： 
  *           PB3  -> SPI1_SCK
  *           PB4  -> SPI1_MISO
  *           PB5  -> SPI1_MOSI
  *           PB6  -> CS (用户自定义)
  *           PB7  -> 其他输出
  *           PB14 -> 其他输出
  * @retval None
  */
void SPI1_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* 1. 使能相关时钟 */
  __HAL_RCC_GPIOB_CLK_ENABLE();  
  __HAL_RCC_SPI1_CLK_ENABLE(); 

  /* 2. 配置片选脚 (这里示例为 PB6) */
  GPIO_InitStruct.Pin   = GPIO_PIN_6;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  // 片选拉高（不选中）
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);

  /* 3. 配置 SPI SCK / MISO / MOSI 引脚: PB3 / PB4 / PB5 (AF5) */
  GPIO_InitStruct.Pin       = GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5;
  GPIO_InitStruct.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull      = GPIO_PULLUP;
  GPIO_InitStruct.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* 4. 配置其他可能需要的输出脚 (这里对应原代码的 PB7, PB14) */
  GPIO_InitStruct.Pin   = GPIO_PIN_7;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);

  GPIO_InitStruct.Pin   = GPIO_PIN_14;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET);

  /* 5. 配置 SPI1 参数 */
  hspi1.Instance               = SPI1;
  hspi1.Init.Mode              = SPI_MODE_MASTER;                         // 主机模式
  hspi1.Init.Direction         = SPI_DIRECTION_2LINES;                   // 全双工
  hspi1.Init.DataSize          = SPI_DATASIZE_8BIT;                      // 8位帧结构
  hspi1.Init.CLKPolarity       = SPI_POLARITY_HIGH;                      // 空闲时SCK为高
  hspi1.Init.CLKPhase          = SPI_PHASE_2EDGE;                        // 第二个沿采样
  hspi1.Init.NSS               = SPI_NSS_SOFT;                           // 软件管理 NSS
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;                // 预分频
  hspi1.Init.FirstBit          = SPI_FIRSTBIT_MSB;                       // 高位在前
  hspi1.Init.TIMode            = SPI_TIMODE_DISABLE;                     // 关闭 TI 模式
  hspi1.Init.CRCCalculation    = SPI_CRCCALCULATION_DISABLE;             // 不使用 CRC
  hspi1.Init.CRCPolynomial     = 7;                                      // CRC 多项式(若启用)
  /* 若需要支持 NSS 硬件管理，可修改相关设置 */

  /* 6. 初始化 SPI 外设 */
//  if (HAL_SPI_Init(&hspi1) != HAL_OK)
//  {
//    // 用户可在此添加报错处理
//    Error_Handler();
//  }
  HAL_SPI_Init(&hspi1);

//  __HAL_SPI_ENABLE(&hspi1);
}

/**
  * @brief  使用 SPI1 同时发送并接收一个字节
  * @param  TxData: 要发送的字节
  * @retval 接收到的字节
  */
uint8_t SPI1_ReadWriteByte(uint8_t TxData)
{
  uint8_t RxData = 0;
  if (HAL_SPI_TransmitReceive(&hspi1, &TxData, &RxData, 1, 10) != HAL_OK)
  {
    // 用户可在此添加报错处理或超时处理
    // 可返回一个默认值，如 0xFF
  }
  return RxData;
}

/**
  * @brief  SPI 写一个寄存器
  */
void SPI1_ByteWrite(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t data)
{
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_RESET);   // CS 拉低
  SPI1_ReadWriteByte(regAddr);
  SPI1_ReadWriteByte(data);
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_SET);     // CS 拉高
}

/**
  * @brief  SPI 读一个寄存器
  */
uint8_t SPI1_ByteRead(uint16_t GPIO_Pin_CS, uint8_t regAddr)
{
  uint8_t regVal;
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_RESET);
  SPI1_ReadWriteByte(regAddr | 0x80);  // 读标记(根据实际器件要求或许不同)
  regVal = SPI1_ReadWriteByte(0xFF);   // 读数据
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_SET);
  return regVal;
}

/**
  * @brief  SPI 连续写
  */
void SPI1_BufferWrite(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t *pBuffer, uint16_t NumByteToWrite)
{
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_RESET);
  SPI1_ReadWriteByte(regAddr); // 写寄存器地址
  // 直接发送数据
  if (HAL_SPI_Transmit(&hspi1, pBuffer, NumByteToWrite, 50) != HAL_OK)
  {
    // 用户可在此添加超时处理
  }
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_SET);
}

/**
  * @brief  SPI 连续读
  */
void SPI1_BufferRead(uint16_t GPIO_Pin_CS, uint8_t regAddr, uint8_t *pBuffer, uint16_t NumByteToRead)
{
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_RESET);
  SPI1_ReadWriteByte(regAddr | 0x80); // 读标记
  // 直接接收数据
  if (HAL_SPI_Receive(&hspi1, pBuffer, NumByteToRead, 50) != HAL_OK)
  {
    // 用户可在此添加超时处理
  }
  HAL_GPIO_WritePin(GPIOB, GPIO_Pin_CS, GPIO_PIN_SET);
}






