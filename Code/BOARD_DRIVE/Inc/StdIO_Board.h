/*
 * @Author: wangkai
 * @Date: 2022-10-19 21:12:22
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-11 14:20:38
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\BOARD_DRIVE\Inc\StdIO_Board.h
 * @Description:
 *
 * Copyright (c) 2022 by ${wangkai}, All Rights Reserved.
 */
#ifndef __STDIO_B
#define __STDIO_B
#include "sys.h"
/*重定义板载母电压输出mos1管的信息，该端口是PE1，类型应为输出*/
#define MOS_SV_1_CLOCK RCC_APB2Periph_GPIOE //母电压输出的mos管1 时钟定义
#define MOS_SV_1_BUS GPIOE                  //母电压输出的mos管1 总线定义
#define MOS_SV_1_PORT GPIO_Pin_1            //母电压输出的mos管1 端口定义
/*重定义板载母电压输出mos2管的信息，该端口是PE0，类型应为输出*/
#define MOS_SV_2_CLOCK RCC_APB2Periph_GPIOE //母电压输出的mos管2 时钟定义
#define MOS_SV_2_BUS GPIOE                  //母电压输出的mos管2 总线定义
#define MOS_SV_2_PORT GPIO_Pin_0            //母电压输出的mos管2 端口定义
/*重定义板载12v电压输出mos1管的信息，该端口是PB9，类型应为输出*/
#define MOS_12V_1_CLOCK RCC_APB2Periph_GPIOB // 12v电压输出的mos管1 时钟定义
#define MOS_12V_1_BUS GPIOB                  // 12v电压输出的mos管1 总线定义
#define MOS_12V_1_PORT GPIO_Pin_9            // 12v电压输出的mos管1 端口定义
/*重定义板载12v电压输出mos2管的信息，该端口是PB8，类型应为输出*/
#define MOS_12V_2_CLOCK RCC_APB2Periph_GPIOB // 12v电压输出的mos管2 时钟定义
#define MOS_12V_2_BUS GPIOB                  // 12v电压输出的mos管2 总线定义
#define MOS_12V_2_PORT GPIO_Pin_8            // 12v电压输出的mos管2 端口定义

#define BOARD_RUN_CLOCK RCC_APB2Periph_GPIOE
#define BOARD_RUN_BUS GPIOE
#define BOARD_RUN_PORT GPIO_Pin_2
#define BOARD_RUN_ON GPIO_ResetBits(BOARD_RUN_BUS, BOARD_RUN_PORT);
#define BOARD_RUN_OFF GPIO_SetBits(BOARD_RUN_BUS, BOARD_RUN_PORT);

#define BOARD_WAR_CLOCK RCC_APB2Periph_GPIOE
#define BOARD_WAR_BUS GPIOE
#define BOARD_WAR_PORT GPIO_Pin_3
#define BOARD_WAR_ON GPIO_ResetBits(BOARD_WAR_BUS, BOARD_WAR_PORT);
#define BOARD_WAR_OFF GPIO_SetBits(BOARD_WAR_BUS, BOARD_WAR_PORT);

#define BOARD_ERR_CLOCK RCC_APB2Periph_GPIOE
#define BOARD_ERR_BUS GPIOE
#define BOARD_ERR_PORT GPIO_Pin_4
#define BOARD_ERR_ON GPIO_ResetBits(BOARD_ERR_BUS, BOARD_ERR_PORT);
#define BOARD_ERR_OFF GPIO_SetBits(BOARD_ERR_BUS, BOARD_ERR_PORT);

#define BOARD_BEEP_CLOCK RCC_APB2Periph_GPIOA
#define BOARD_BEEP_BUS GPIOA
#define BOARD_BEEP_PORT GPIO_Pin_8
#define BOARD_BEEP_ON GPIO_SetBits(BOARD_BEEP_BUS, BOARD_BEEP_PORT);
#define BOARD_BEEP_OFF GPIO_ResetBits(BOARD_BEEP_BUS, BOARD_BEEP_PORT);

#define MOTORDC_PWM1_CLOCK RCC_APB2Periph_GPIOC
#define MOTORDC_PWM1_BUS GPIOC
#define MOTORDC_PWM1_PORT GPIO_Pin_7
#define MOTORDC_PWM1_ON GPIO_ResetBits(MOTORDC_PWM1_BUS, MOTORDC_PWM1_PORT);
#define MOTORDC_PWM1_OFF GPIO_SetBits(MOTORDC_PWM1_BUS, MOTORDC_PWM1_PORT);

#define MOTORDC_PWM2_CLOCK RCC_APB2Periph_GPIOC
#define MOTORDC_PWM2_BUS GPIOC
#define MOTORDC_PWM2_PORT GPIO_Pin_6
#define MOTORDC_PWM2_ON GPIO_ResetBits(MOTORDC_PWM2_BUS, MOTORDC_PWM2_PORT);
#define MOTORDC_PWM2_OFF GPIO_SetBits(MOTORDC_PWM2_BUS, MOTORDC_PWM2_PORT);

#define MOTORDC_SD_CLOCK RCC_APB2Periph_GPIOC
#define MOTORDC_SD_BUS GPIOC
#define MOTORDC_SD_PORT GPIO_Pin_8
#define MOTORDC_SD_ON GPIO_ResetBits(MOTORDC_SD_BUS, MOTORDC_SD_PORT);
#define MOTORDC_SD_OFF GPIO_SetBits(MOTORDC_SD_BUS, MOTORDC_SD_PORT);

#define SOURCE_MOS1_ON (PEout(1) = 1)
#define SOURCE_MOS1_OFF (PEout(1) = 0)

#define SOURCE_MOS2_ON (PEout(0) = 1)
#define SOURCE_MOS2_OFF (PEout(0) = 0)

#define SOURCE_12V1_ON (PBout(9) = 1)
#define SOURCE_12V1_OFF (PBout(9) = 0)

#define SOURCE_12V2_ON (PBout(8) = 1)
#define SOURCE_12V2_OFF (PBout(8) = 0)

#define REALY1_ON (PBout(6) = 1)
#define REALY1_OFF (PBout(6) = 0)

#define REALY2_ON (PBout(5) = 1)
#define REALY2_OFF (PBout(5) = 0)

#define REALY3_ON (PDout(7) = 1)
#define REALY3_OFF (PDout(7) = 0)

#define REALY4_ON (PDout(6) = 1)
#define REALY4_OFF (PDout(6) = 0)

void StdIO_OutPut_Init(void);
void StdIO_InPut_Init(void);
void InputIO_Exit_Init(void);
void Disable_Line(uint8_t Source);
void Enable_Line(uint8_t Source);
#endif
