/*
 * @Descripttion: 
 * @version: 
 * @Author: wangkai
 * @Date: 2021-01-05 15:39:07
 * @LastEditors: wangkai
 * @LastEditTime: 2021-01-13 14:49:52
 */
#ifndef __TIMER_H
#define __TIMER_H
#include "sys.h"

void TIM3_Int_Init(u16 arr,u16 psc);

extern volatile unsigned long long FreeRTOSRunTimeTicks;
void ConfigureTimeForRunTimeStats(void);
#endif
