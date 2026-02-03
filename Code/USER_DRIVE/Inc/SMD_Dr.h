/*
 * @Author: wangkai
 * @Date: 2022-11-01 14:55:02
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-10 00:15:47
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\USER_DRIVE\Inc\SMD_Dr.h
 * @Description:
 *
 * Copyright (c) 2022 by ${wangkai}, All Rights Reserved.
 */
#ifndef __SMD_DR
#define __SMD_DR
#include "sys.h"
#include "delay.h"
#include "SMD_Board.h"
#include "EEROM_Dr.h"
#include <string.h>
extern uint16_t StepMotorLoc[21];
void Read_SMD_Loction(void);
void Set_SMD_Loction(void);
#endif
