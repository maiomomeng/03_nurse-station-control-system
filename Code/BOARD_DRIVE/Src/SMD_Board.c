/*
 * @Author: wangkai
 * @Date: 2022-11-01 14:53:05
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-09 23:01:29
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\BOARD_DRIVE\Src\SMD_Board.c
 * @Description:
 *
 * Copyright (c) 2022 by wangkai, All Rights Reserved.
 */

#include "SMD_Board.h"
#include "Thread.h"
STEPMOTOR_GROUP PA3_SMD_H; //
/**
 * @description:失能某一个线的外部中断
 * @Author: wangkai
 * @Date: 2022-11-06 22:00:14
 * @param {uint8_t} Source
 * @return {*}
 */
void Disable_Line(uint8_t Source)
{
  EXTI->IMR &= ~(1 << Source); //屏蔽
}
/**
 * @description: 使能某一个线的外部中断
 * @Author: wangkai
 * @Date: 2022-11-06 22:00:39
 * @param {uint8_t} Source
 * @return {*}
 */
void Enable_Line(uint8_t Source)
{
  EXTI->IMR |= (1 << Source);
}
/**
 * @description: 步进电机io口初始化函数
 * @Author: wangkai
 * @Date: 2022-11-06 22:00:53
 * @return {*}
 */
void StepMotorIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;

  RCC_APB2PeriphClockCmd(STEPMOTOR_EN_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = STEPMOTOR_EN_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(STEPMOTOR_EN_BUS, &GPIO_InitStructure);
  GPIO_SetBits(STEPMOTOR_EN_BUS, STEPMOTOR_EN_PORT);

  RCC_APB2PeriphClockCmd(STEPMOTOR_DR_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = STEPMOTOR_DR_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(STEPMOTOR_DR_BUS, &GPIO_InitStructure);
  GPIO_SetBits(STEPMOTOR_DR_BUS, STEPMOTOR_DR_PORT);

  RCC_APB2PeriphClockCmd(STEPMOTOR_PU_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = STEPMOTOR_PU_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(STEPMOTOR_PU_BUS, &GPIO_InitStructure);
  GPIO_SetBits(STEPMOTOR_PU_BUS, STEPMOTOR_PU_PORT);

  RCC_APB2PeriphClockCmd(STEPMOTOR_ZERO_CLOCK, ENABLE);
  GPIO_InitStructure.GPIO_Pin = STEPMOTOR_ZERO_PORT;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(STEPMOTOR_ZERO_BUS, &GPIO_InitStructure);

 

}
/**
 * @description:读取零点开关的状态，带滤波。
 * @Author: wangkai
 * @Date: 2022-11-02 21:37:27
 * @param {uint8_t} FilterTimes
 * @return ZEROSTASTUS: 零点触发状态 ACTIVE / INACTIVE
 */
ZEROSTASTUS ReadZeroStatus_Filter(uint8_t FilterTimes)
{
  uint8_t Times = FilterTimes;
  uint8_t Times0 = 0;
  uint8_t Times1 = 0;
  while (Times-- != 0)
  {
    if (GPIO_ReadInputDataBit(STEPMOTOR_ZERO_BUS, STEPMOTOR_ZERO_PORT) == 0)
    {
      Times0++;
    }
    else if (GPIO_ReadInputDataBit(STEPMOTOR_ZERO_BUS, STEPMOTOR_ZERO_PORT) == 1)
    {
      Times1++;
    }
    if (Times0 > (FilterTimes / 2))
    {
      return ACTIVE;
    }
    else if (Times1 > (FilterTimes / 2))
    {
      return INACTIVE;
    }
    vTaskDelay(10);
  }
  return (Times0 >= Times1) ? ACTIVE : INACTIVE;
}
/**
 * @description: 步进电机定时器初始化
 * @Author: wangkai
 * @Date: 2022-11-06 22:01:58
 * @return {*}
 */
void StepTimerInit(void)
{
  NVIC_InitTypeDef NVIC_InitStructure;
  TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
  uint32_t usPeriod;
  uint16_t usPrescaler;
  uint32_t uiTIMxCLK;

  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5, ENABLE);

  uiTIMxCLK = SystemCoreClock;
  usPrescaler = uiTIMxCLK / 1000000;
  usPeriod = 0xFFFF;

  /* Time base configuration */
  TIM_TimeBaseStructure.TIM_Period = usPeriod;
  TIM_TimeBaseStructure.TIM_Prescaler = usPrescaler;
  TIM_TimeBaseStructure.TIM_ClockDivision = 0;
  TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
  TIM_TimeBaseInit(TIM5, &TIM_TimeBaseStructure);

  /* TIMx enable counter */
  TIM_Cmd(TIM5, ENABLE);

  NVIC_InitStructure.NVIC_IRQChannel = TIM5_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 6;
  // NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);
}

static void (*s_TIM_CallBackSMD)(void);
/**
 * @description:步进电机定时器定时设置函数
 * @Author: wangkai
 * @Date: 2022-11-06 22:02:24
 * @param {uint8_t} _CC：定时器通道
 * @param {uint32_t} _uiTimeOut定时时间 单位微秒
 * @param {void} *_pCallBack：回调函数，在定时执行完毕之后运行的函数
 * @return {*}
 */
void Motor_HardTimer(uint8_t _CC, uint32_t _uiTimeOut, void *_pCallBack)
{
  uint32_t cnt_now;
  uint32_t cnt_tar;

  if (_uiTimeOut < 5)
  {
    ;
  }
  else
  {
    _uiTimeOut -= 5;
  }

  cnt_now = TIM_GetCounter(TIM5); /*  */
  cnt_tar = cnt_now + _uiTimeOut; /* ? */
  if (_CC == 1)
  {
    s_TIM_CallBackSMD = (void (*)(void))_pCallBack;
    TIM_SetCompare1(TIM5, cnt_tar); /*  */
    TIM_ClearITPendingBit(TIM5, TIM_IT_CC1);
    TIM_ITConfig(TIM5, TIM_IT_CC1, ENABLE); /*  */
  }
  else
  {
    return;
  }
}
/**
 * @description:步进电机定时器到达之后的回调函数
 * @Author: wangkai
 * @Date: 2022-11-06 22:03:26
 * @return {*}
 */
void StepCallback(void)
{
  if (BinarySMD_StepCallback != NULL)
  {
    BaseType_t xHigherPriorityTaskWoken;
    xSemaphoreGiveFromISR(BinarySMD_StepCallback, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
  }
}

/**
 * @description: 中断函数
 * @Author: wangkai
 * @Date: 2022-11-06 22:04:02
 * @return {*}
 */
void TIM5_IRQHandler(void)
{
  if (TIM_GetITStatus(TIM5, TIM_IT_CC1))
  {
    TIM_ClearITPendingBit(TIM5, TIM_IT_CC1);
    TIM_ITConfig(TIM5, TIM_IT_CC1, DISABLE); /*  */

    s_TIM_CallBackSMD();
  }
}

extern __IO u32 Timing_1ms; //这个数在系统滴答定时器中累加
float Vccdatasheet[15000];  //加减速区间表，以时间换空间

/**
 * @description: 步进电机运行一步的函数
 * @Author: wangkai
 * @Date: 2022-11-06 22:05:09
 * @param {float} Speed
 * @return {*}
 */
void StepMotor_OneStep(float Speed)
{
  if (PA3_SMD_H.UrgentSingle == true) //如果步进电机挂紧急状态，运动将不会被执行
  {
    return;
  }
  GPIO_SetBits(STEPMOTOR_PU_BUS, STEPMOTOR_PU_PORT);
  Motor_HardTimer(1, Speed, (void *)StepCallback);       //开始定时
  xSemaphoreTake(BinarySMD_StepCallback, portMAX_DELAY); //等待定时器定时完毕
  GPIO_ResetBits(STEPMOTOR_PU_BUS, STEPMOTOR_PU_PORT);
  Motor_HardTimer(1, Speed, (void *)StepCallback);       //开始定时
  xSemaphoreTake(BinarySMD_StepCallback, portMAX_DELAY); //等待定时器定时完毕
  if (PA3_SMD_H.Dir == POSITIVE && PA3_SMD_H.AbsLotion != 0xffffffff)
  {
    PA3_SMD_H.AbsLotion++;
  }
  else if (PA3_SMD_H.Dir == NEGATIVE && PA3_SMD_H.AbsLotion != 0)
  {
    PA3_SMD_H.AbsLotion--;
  }
  else
  {
  }
}
/**
 * @description: 设置步进电机的向
 * @Author: wangkai
 * @Date: 2022-11-07 17:52:40
 * @param {DIRECTION} Dir
 * @return {*}
 */
void SMD_Set_Dir(DIRECTION Dir)
{
  GPIO_WriteBit(STEPMOTOR_DR_BUS, STEPMOTOR_DR_PORT, (BitAction)Dir);
  PA3_SMD_H.Dir = Dir; //更新电机的运动方向
}
/**
 * @Author: wangkai
 * @description:步进电机梯形加减速函数
 * @param {float} VBegin开始速度，单位圈每秒
 * @param {float} VEnd：结束速度，单位圈每秒
 * @param {float} TVcc：加速时间 单位毫秒
 * @param {DIRECTION} Dir：方向
 * @param {uint64_t} TolStep：总运行步数
 * @return {uint64_t}:本次执行实际运行步数，因为考虑到电机挂紧急状态，必须知道电机因为紧急停止之后的状态
 */
uint64_t StepMotor_Move_Trapezoid(float VBegin, float VEnd, float TVcc, DIRECTION Dir, uint64_t TolStep)
{
  float StartStepV = (VBegin * STEP_SUBDIV) / 1000000;             //开始速度转化成步每微秒
  float EndStepV = (VEnd * STEP_SUBDIV) / 1000000;                 //结束速度转换成步每微秒
  float AlphaV = (EndStepV - StartStepV) / (TVcc * 1000.000);      //加速度 步每微秒平方
  float T = TVcc * 1000;                                           //变速时间，单程，微秒
  uint32_t TolAccStep = StartStepV * T + (AlphaV * (T) * (T)) / 2; //变速行程，单位步

  // printf("%15.14lf\r\n", AlphaV);
  // printf("%d\r\n", Dir);
  // printf("******%d\r\n", (uint32_t)TolStep);
  // printf("%d**%d**%d\r\n", TolAccStep, TolAccStep, TolAccStep * 2);
  SMD_Set_Dir(Dir);                 //设置电机的方向
  vTaskDelay(100);                  //方向信号保持
  uint32_t a = 1;                   //变速表寻址变量
  Vccdatasheet[0] = 1 / StartStepV; //变速表中将速度变为频率
  printf("%d\r\n", Timing_1ms);
  uint64_t testcount = 0; //一个测试变量
  while (a < TolAccStep)  //计算变速区间表
  {
    Vccdatasheet[a] = 1 / ((1 / Vccdatasheet[a - 1]) + (AlphaV * Vccdatasheet[a - 1]));
    a++;
  }
  a = 0;
  if (TolStep <= (TolAccStep * 2)) //如果说变速区间的总行程大于需要的行程，那就是加速---减速
  {
    //
    while (a < TolStep / 2)
    {
      StepMotor_OneStep(Vccdatasheet[a] / 2);
      a++;
      testcount++;
    }
    a = a - 1;
    if (TolStep % 2 == 1)
    {
      StepMotor_OneStep(Vccdatasheet[a] / 2);
      testcount++;
    }
    else
    {
    }
    while (a != 0)
    {
      StepMotor_OneStep(Vccdatasheet[a] / 2);
      a--;
      testcount++;
    }
    StepMotor_OneStep(Vccdatasheet[0] / 2);
    testcount++;
    //	(TolAccStep%2==1)?(StepMotor_OneStep(Vccdatasheet[a-1]/2)):a;
  }
  else //正常情况下是加速-匀速-减速
  {
    while (a < TolAccStep)
    {
      StepMotor_OneStep(Vccdatasheet[a] / 2);
      a++;
      testcount++;
    }
    a = a - 1;
    uint32_t LeftCount = TolStep - TolAccStep * 2;
    while (LeftCount != 0)
    {
      StepMotor_OneStep(Vccdatasheet[a] / 2);
      LeftCount--;
      testcount++;
    }
    while (a != 0)
    {
      StepMotor_OneStep(Vccdatasheet[a] / 2);
      a--;
      testcount++;
    }
    StepMotor_OneStep(Vccdatasheet[a] / 2);
    testcount++;
  }
  /******************************************************/
}
/**
 * @Author: wangkai
 * @description:
 * @param {float} VBegin
 * @param {float} VEnd
 * @param {float} TVcc
 * @param {DIRECTION} Dir
 * @param {uint64_t} AbsLoction
 * @return {*}
 */
uint64_t StepMotor_Move_ABSLoction(float VBegin, float VEnd, float TVcc, DIRECTION Dir, uint64_t AbsLoction)
{
}

/**
 * @description: 找零函数
 * @Author: wangkai
 * @Date: 2022-11-03 17:08:04
 * @param {float} VFindzero：找零速度
 * @return {FINDZEROSTATUS}找零状态
 */
FINDZEROSTATUS StepMotor_FindZero(float VFindzero)
{
  PA3_SMD_H.FindzeroFlag = NEVER_DO;
  float FindZero_T_V = 1 / ((VFindzero * STEP_SUBDIV) / 1000000); //把圈每秒换算成微秒每步
  while (PA3_SMD_H.FindzeroFlag != ALREADY_DO)
  {
    switch (PA3_SMD_H.FindzeroFlag)
    {
    case NEVER_DO: //从未找过零
    {
      //检测是否一开始就在零点开关上，如果一开始就在零点开关上，状态机状态改变为IS_ALWAYSZERO
      PA3_SMD_H.FindzeroFlag = (ReadZeroStatus_Filter(10) == ACTIVE) ? IS_ALWAYSZERO : IS_FINDZERO;
      if (PA3_SMD_H.FindzeroFlag == IS_FINDZERO)
      {
        SMD_Set_Dir(NEGATIVE); //更改方向为反向，为下一个状态做准备，下一个状态为找零
        vTaskDelay(50);        //保持换向信号稳定
        Enable_Line(5);        //开启零点开关中断
      }
      break;
    }
    case IS_ALWAYSZERO: //一开始就是始终在零点开关上，这时候要向正方向走一圈松开零点
    {
      StepMotor_Move_Trapezoid(VFindzero, VFindzero, 500, POSITIVE, STEP_SUBDIV / 2); //正向走一圈松开这个零点信号
      if (GPIO_ReadInputDataBit(STEPMOTOR_ZERO_BUS, STEPMOTOR_ZERO_PORT) == INACTIVE)
      {
        SMD_Set_Dir(NEGATIVE); //更改方向为反向，为例下一个状态做准备，下一个状态为找零
        vTaskDelay(50);        //保持换向信号稳定
        PA3_SMD_H.FindzeroFlag = IS_FINDZERO;
        Enable_Line(5); //开启零点开关中断
      }
      else
      {
        PA3_SMD_H.FindzeroFlag = IS_ALWAYSZERO;
      }
      break;
    }
    case IS_FINDZERO: //找零状态，一直往零点开关行走
    {
      StepMotor_OneStep(FindZero_T_V / 2); //这个地方直到外部中断中检测到找零开关的状态变换，会更改此处状态机状态为IS_FINDARRVEZERO
      break;
    }
    case IS_FINDARRVEZERO: //找零压到零点了
    {
      Disable_Line(5);
      SMD_Set_Dir(POSITIVE);                                                                      //更改方向为正向，往远离零点方向行走
      vTaskDelay(50);                                                                             //保持换向信号稳定
      StepMotor_Move_Trapezoid(VFindzero / 2.0, VFindzero / 2.0, 500, POSITIVE, STEP_SUBDIV / 6); //正向走一圈松开这个零点信号
      PA3_SMD_H.FindzeroFlag = IS_LIVEZERO;
      Enable_Line(5);
      break;
    }
    case IS_LIVEZERO: //
    {
      PA3_SMD_H.FindzeroFlag = (ReadZeroStatus_Filter(10) == INACTIVE) ? IS_LIVEZEOCOMPLETE : IS_FINDARRVEZERO;
      // StepMotor_OneStep(FindZero_T_V / 2); //保持换向信号稳定
      break;
    }
    case IS_LIVEZEOCOMPLETE: //
    {
      Disable_Line(5);
      SMD_Set_Dir(NEGATIVE); //更改方向为反向，为例下一个状态做准备，下一个状态为找零
      vTaskDelay(50);        //保持换向信号稳定
      Enable_Line(5);
      PA3_SMD_H.FindzeroFlag = IS_BACKZERO;
      break;
    }
    case IS_BACKZERO:
    {
      StepMotor_OneStep((FindZero_T_V / 2) * 10); //
      break;
    }
    case IS_BACKSUCCESS:
    {
      Disable_Line(5);
      PA3_SMD_H.AbsLotion = 0; //设置电机属性：电机绝对位置为0
      PA3_SMD_H.TargetLoction = 0;
      PA3_SMD_H.In_Place = ALREADY_INPLACE;
			PA3_SMD_H.FindzeroFlag = ALREADY_DO;

      break;
    }
    default:
      break;
    }
  }
  return ALREADY_DO;
}
void SMD_ZeroActive_Process(void)
{
  if (PA3_SMD_H.FindzeroFlag == IS_FINDZERO)
  {
    if (GPIO_ReadInputDataBit(STEPMOTOR_ZERO_BUS, STEPMOTOR_ZERO_PORT) == ACTIVE)
    {
      PA3_SMD_H.FindzeroFlag = IS_FINDARRVEZERO;
    }
  }
  else if (PA3_SMD_H.FindzeroFlag == IS_LIVEZERO)
  {
    if (GPIO_ReadInputDataBit(STEPMOTOR_ZERO_BUS, STEPMOTOR_ZERO_PORT) == INACTIVE)
    {
      PA3_SMD_H.FindzeroFlag = IS_LIVEZEOCOMPLETE;
    }
  }
  else if (PA3_SMD_H.FindzeroFlag == IS_BACKZERO)
  {
    if (GPIO_ReadInputDataBit(STEPMOTOR_ZERO_BUS, STEPMOTOR_ZERO_PORT) == ACTIVE)
    {
      PA3_SMD_H.FindzeroFlag = IS_BACKSUCCESS;
    }
  }
}

