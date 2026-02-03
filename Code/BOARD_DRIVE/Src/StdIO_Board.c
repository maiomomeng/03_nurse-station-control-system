/*
 * @Author: error: git config user.name && git config user.email & please set dead value or install git
 * @Date: 2022-09-29 15:40:06
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-10 20:53:42
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\BOARD_DRIVE\Src\StdIO_Board.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "StdIO_Board.h"
#include "Thread.h"
#include "UserFunction.h"

void Disable_Line(uint8_t Source);
void Enable_Line(uint8_t Source);
void StdIO_OutPut_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
  RCC_APB2PeriphClockCmd(BOARD_RUN_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = BOARD_RUN_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

  GPIO_Init(BOARD_RUN_BUS, &GPIO_InitStructure);
  GPIO_SetBits(BOARD_RUN_BUS, BOARD_RUN_PORT);

  RCC_APB2PeriphClockCmd(BOARD_WAR_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = BOARD_WAR_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

  GPIO_Init(BOARD_WAR_BUS, &GPIO_InitStructure);
  GPIO_SetBits(BOARD_WAR_BUS, BOARD_WAR_PORT);

  RCC_APB2PeriphClockCmd(BOARD_ERR_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = BOARD_ERR_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

  GPIO_Init(BOARD_ERR_BUS, &GPIO_InitStructure);
  GPIO_SetBits(BOARD_ERR_BUS, BOARD_ERR_PORT);

  RCC_APB2PeriphClockCmd(BOARD_BEEP_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = BOARD_BEEP_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(BOARD_BEEP_BUS, &GPIO_InitStructure);
  GPIO_ResetBits(BOARD_BEEP_BUS, BOARD_BEEP_PORT);

  RCC_APB2PeriphClockCmd(MOTORDC_PWM1_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = MOTORDC_PWM1_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

  GPIO_Init(MOTORDC_PWM1_BUS, &GPIO_InitStructure);
  GPIO_ResetBits(MOTORDC_PWM1_BUS, MOTORDC_PWM1_PORT);

  RCC_APB2PeriphClockCmd(MOTORDC_PWM2_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = MOTORDC_PWM2_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

  GPIO_Init(MOTORDC_PWM2_BUS, &GPIO_InitStructure);
  GPIO_ResetBits(MOTORDC_PWM2_BUS, MOTORDC_PWM2_PORT);

  RCC_APB2PeriphClockCmd(MOTORDC_SD_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = MOTORDC_SD_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(MOTORDC_SD_BUS, &GPIO_InitStructure);
  GPIO_SetBits(MOTORDC_SD_BUS, MOTORDC_SD_PORT);

  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_8;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &GPIO_InitStructure);
  GPIO_SetBits(GPIOB, GPIO_Pin_9 | GPIO_Pin_8);
  //
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_0;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOE, &GPIO_InitStructure);
  GPIO_ResetBits(GPIOE, GPIO_Pin_1 | GPIO_Pin_0);
  //继电器
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOD, &GPIO_InitStructure);
  GPIO_ResetBits(GPIOD, GPIO_Pin_6 | GPIO_Pin_7);

  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &GPIO_InitStructure);
  GPIO_ResetBits(GPIOB, GPIO_Pin_5 | GPIO_Pin_6);
}
void StdIO_InPut_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
  //母电压传感器接口1 2 12V传感器接口1
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOA, &GPIO_InitStructure);
  // 12V接口2
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOC, &GPIO_InitStructure);
  // 12V接口3  4
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOB, &GPIO_InitStructure);
  // 5V接口1  2
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOE, &GPIO_InitStructure);
}
void InputIO_Exit_Init(void)
{
  EXTI_InitTypeDef EXTI_InitStructure;
  NVIC_InitTypeDef NVIC_InitStructure;
  /*************************激光1所用中断***********************************/
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE); //外部中断，需要使能AFIO时钟
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource5);
  EXTI_InitStructure.EXTI_Line = EXTI_Line5;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; //下降沿触发
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure); //根据EXTI_InitStruct中指定的参数初始化外设EXTI寄存器

  NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;           //使能按键所在的外部中断通道
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x06; //抢占优先级2，
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x00;        //子优先级1
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;              //使能外部中断通道
  NVIC_Init(&NVIC_InitStructure);
  Enable_Line(5);

  /*************************激光2所用中断***********************************/
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE); //外部中断，需要使能AFIO时钟
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource4);
  EXTI_InitStructure.EXTI_Line = EXTI_Line4;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; //下降沿触发
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure); //根据EXTI_InitStruct中指定的参数初始化外设EXTI寄存器

  NVIC_InitStructure.NVIC_IRQChannel = EXTI4_IRQn;             //使能按键所在的外部中断通道
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x06; //抢占优先级2，
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x00;        //子优先级1
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;              //使能外部中断通道
  NVIC_Init(&NVIC_InitStructure);
  Disable_Line(4);
  /*************************激光3所用中断***********************************/
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE); //外部中断，需要使能AFIO时钟
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource1);
  EXTI_InitStructure.EXTI_Line = EXTI_Line1;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; //下降沿触发
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure); //根据EXTI_InitStruct中指定的参数初始化外设EXTI寄存器

  NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;             //使能按键所在的外部中断通道
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x06; //抢占优先级2，
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x00;        //子优先级1
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;              //使能外部中断通道
  NVIC_Init(&NVIC_InitStructure);
  Disable_Line(1);

  /*************************激光4所用中断***********************************/
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE); //外部中断，需要使能AFIO时钟
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource2);
  EXTI_InitStructure.EXTI_Line = EXTI_Line2;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; //下降沿触发
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure); //根据EXTI_InitStruct中指定的参数初始化外设EXTI寄存器

  NVIC_InitStructure.NVIC_IRQChannel = EXTI2_IRQn;             //使能按键所在的外部中断通道
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x06; //抢占优先级2，
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x00;        //子优先级1
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;              //使能外部中断通道
  NVIC_Init(&NVIC_InitStructure);
  Disable_Line(2);
}
void SMD_ZeroActive_Process(void);

void EXTI9_5_IRQHandler(void)
{
	static uint32_t FallingNum=0;
  if (EXTI_GetITStatus(EXTI_Line5) == SET) //
  {
    FallingNum++;
		Reg[SLAVER_Grating_NUM]=FallingNum/2;
    EXTI_ClearITPendingBit(EXTI_Line5); //清除LINE5线路挂起位
  }

}

void EXTI4_IRQHandler(void)
{
  if (EXTI_GetITStatus(EXTI_Line4) == SET) //
  {
    Disable_Line(4);
    if (BinarySem_Laser != NULL)
    {
      BaseType_t xHigherPriorityTaskWoken;
      xSemaphoreGiveFromISR(BinarySem_Laser, &xHigherPriorityTaskWoken);
      portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
    EXTI_ClearITPendingBit(EXTI_Line4); //清除LINE5线路挂起位
  }
}
void EXTI1_IRQHandler(void)
{
  if (EXTI_GetITStatus(EXTI_Line1) == SET) //
  {
    Disable_Line(1);
    if (BinarySem_Laser != NULL)
    {
      BaseType_t xHigherPriorityTaskWoken;
      xSemaphoreGiveFromISR(BinarySem_Laser, &xHigherPriorityTaskWoken);
      portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
    EXTI_ClearITPendingBit(EXTI_Line1); //清除LINE5线路挂起位
  }
}
void EXTI2_IRQHandler(void)
{
  if (EXTI_GetITStatus(EXTI_Line2) == SET) //
  {
    Disable_Line(2);
    if (BinarySem_Laser != NULL)
    {
      BaseType_t xHigherPriorityTaskWoken;
      xSemaphoreGiveFromISR(BinarySem_Laser, &xHigherPriorityTaskWoken);
      portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
    EXTI_ClearITPendingBit(EXTI_Line2); //清除LINE5线路挂起位
  }
}