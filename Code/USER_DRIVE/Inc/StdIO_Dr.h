/*
 * @Author: wangkai
 * @Date: 2022-10-19 21:12:22
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-07 12:34:54
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\USER_DRIVE\Inc\StdIO_Dr.h
 * @Description:
 *
 * Copyright (c) 2022 by ${wangkai}, All Rights Reserved.
 */
#ifndef __STDIO_DR
#define __STDIO_DR
#include "StdIO_Board.h"
void Board_IO_Init(void);
void Board_LEDRun_ON(void);
void Board_LEDRun_OFF(void);
void Board_LEDWAR_ON(void);
void Board_LEDWAR_OFF(void);
void Board_LEDERR_ON(void);
void Board_LEDERR_OFF(void);
void Board_BEEP_ON(void);
void Board_BEEP_OFF(void);
void Grating_Send(void);
void PA3_STDIO_init();
uint8_t Grating_Read(void);
uint8_t Body_Read(void);
uint8_t Lock_Read(void);
void Lock_Open(void);
#endif
