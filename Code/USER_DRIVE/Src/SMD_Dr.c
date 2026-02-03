/*
 * @Author: wangkai
 * @Date: 2022-11-01 14:54:46
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-09 23:51:55
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\USER_DRIVE\Src\SMD_Dr.c
 * @Description:
 *
 * Copyright (c) 2022 by ${wangkai}, All Rights Reserved.
 */
#include "SMD_Dr.h"
#include "UserFunction.h"
uint16_t StepMotorLoc[21] = {0};
/**
 * @description:从EEPROM中读取步进电机的位置值
 * @Author: wangkai
 * @Date: 2022-11-06 22:40:01
 * @return {*}
 */
extern uint16_t Reg[];
void Read_SMD_Loction(void)
{
    memset(StepMotorLoc, 0, sizeof(StepMotorLoc));                  //预设位置清零
    AT24CXX_Read(0, (uint8_t *)StepMotorLoc, sizeof(StepMotorLoc)); //从eerom中读取StepMotorLoc的值
    memcpy(&Reg[SLAVER_LOC_NO1], StepMotorLoc, sizeof(StepMotorLoc));
}
void Set_SMD_Loction(void)
{
    if (memcmp(&Reg[SLAVER_LOC_NO1], StepMotorLoc, sizeof(StepMotorLoc)) != 0) //如果此时发现寄存器中包含的位置信息被改变，就更新StepMotorLoc
    {
        memcpy(StepMotorLoc, &Reg[SLAVER_LOC_NO1], sizeof(StepMotorLoc)); //更新StepMotorLoc
        AT24CXX_Write(0, (uint8_t *)StepMotorLoc, sizeof(StepMotorLoc));  //将更新后的StepMotorLoc放入flash
    }
    memcpy(&Reg[SLAVER_LOC_NO1], StepMotorLoc, sizeof(StepMotorLoc)); //更新reg
}
