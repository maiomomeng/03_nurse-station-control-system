/*
 * @Descripttion: 
 * @version: 
 * @Author: wangkai
 * @Date: 2021-01-11 13:57:23
 * @LastEditors: wangkai
 * @LastEditTime: 2022-10-29 23:33:39
 */
#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "timer.h"
#include "malloc.h"
#include "Thread.h"
#include "bsp_usartx_fifo.h"
#include "bsp_SysTick.h"
#include "modbus_host.h"
#include "SMD_Board.h"
#include "StdIO_Dr.h"

void bsp_InitHardTimer(void)
{
  NVIC_InitTypeDef NVIC_InitStructure;
  TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
  uint32_t usPeriod;
  uint16_t usPrescaler;
  uint32_t uiTIMxCLK;

  /* 使能TIM时钟 */
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

  uiTIMxCLK = SystemCoreClock;
  usPrescaler = uiTIMxCLK / 1000000; /* 分频到周期 1us */
  usPeriod = 0xFFFF;

  /* Time base configuration */
  TIM_TimeBaseStructure.TIM_Period = usPeriod;
  TIM_TimeBaseStructure.TIM_Prescaler = usPrescaler;
  TIM_TimeBaseStructure.TIM_ClockDivision = 0;
  TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
  TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);

  /* TIMx enable counter */
  TIM_Cmd(TIM2, ENABLE);

  NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 10; /* 比串口优先级低 */
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);
}





int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);//设置系统中断优先级分组4	 
	delay_init();	    				//延时函数初始化	
	//	mem_init();										//初始化内部内存池
	Board_IO_Init();

	Usart_FIFO_Init();
  bsp_InitHardTimer();
	Mosbus_Init();							//初始化Modbus
	StepMotorIO_Init();
	//PA3_STDIO_init();
	StepTimerInit();

	AT24CXX_Init(); //储存

	if(0==AT24CXX_Check())
	{
		printf("AT24C02Init Success\r\n");
	}
	else 
	{
		printf("AT24C02Init Fail\r\n");
	}
  xTaskCreate((TaskFunction_t )start_task,            //任务函数
                (const char*    )"start_task",          //任务名称
                (uint16_t       )START_STK_SIZE,        //任务堆栈大小
                (void*          )NULL,                  //传递给任务函数的参数
                (UBaseType_t    )START_TASK_PRIO,       //任务优先级
                (TaskHandle_t*  )&StartTask_Handler);   //任务句柄              
    vTaskStartScheduler() ;          //开启任务调度
}






