/*
 * @Author: wangkai
 * @Date: 2022-11-01 14:53:34
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-09 22:39:59
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\BOARD_DRIVE\Inc\SMD_Board.h
 * @Description:
 *
 * Copyright (c) 2022 by ${wangkai}, All Rights Reserved.
 */
#ifndef __SMD_BOARD
#define __SMD_BOARD
#include "sys.h"
#include "delay.h"

#define STEPMOTOR_EN_CLOCK RCC_APB2Periph_GPIOD
#define STEPMOTOR_DR_CLOCK RCC_APB2Periph_GPIOD
#define STEPMOTOR_PU_CLOCK RCC_APB2Periph_GPIOA
#define STEPMOTOR_ZERO_CLOCK RCC_APB2Periph_GPIOA

#define STEPMOTOR_EN_BUS GPIOD
#define STEPMOTOR_DR_BUS GPIOD
#define STEPMOTOR_PU_BUS GPIOA
#define STEPMOTOR_ZERO_BUS GPIOA

#define STEPMOTOR_EN_PORT GPIO_Pin_11
#define STEPMOTOR_DR_PORT GPIO_Pin_10
#define STEPMOTOR_PU_PORT GPIO_Pin_0
#define STEPMOTOR_ZERO_PORT GPIO_Pin_5

#define STEP_SUBDIV 1600 //
#define SEND2US 1000000	 //
#define MS2US 1000		 //
/// @brief 零点开关状态
typedef enum __ZEROSTASTUS
{
	ACTIVE,	  //电平0是有效电平
	INACTIVE, //电平1是无效电平，就是没有被触发
} ZEROSTASTUS;

/// @brief
typedef enum __DIRECTION
{
	POSITIVE, //
	NEGATIVE, //

} DIRECTION;

/// @brief
typedef enum __FINDZEROSTATUS
{
	NEVER_DO, //
	IS_ALWAYSZERO,
	IS_FINDZERO,
	IS_FINDARRVEZERO,
	IS_LIVEZERO,
	IS_LIVEZEOCOMPLETE,
	IS_BACKZERO,
	IS_BACKSUCCESS,
	ALREADY_DO,		//
	SOMTHING_WRONG, //
} FINDZEROSTATUS;

/// @brief
typedef enum __INPLACESTATUS
{
	NO_INPLACE,		 //
	ALREADY_INPLACE, //
	INPLACE_WRONG,	 //
} INPLACESTATUS;
/// @brief
typedef struct __STEPMOTOR_GROUP
{
	bool IS_Enable;
	uint32_t AbsLotion;			 //电机的绝对位置
	uint32_t TargetLoction;		 //电机目标位置
	FINDZEROSTATUS FindzeroFlag; //找零标志
	DIRECTION Dir;				 //方向
	INPLACESTATUS In_Place;		 //
	bool UrgentSingle;			 //
} STEPMOTOR_GROUP;				 //
extern STEPMOTOR_GROUP PA3_SMD_H;
void StepMotorIO_Init(void);
void StepTimerInit(void); //
uint64_t StepMotor_Move_Trapezoid(float VBegin, float VEnd, float TVcc, DIRECTION Dir, uint64_t TolStep);
#endif
