/*
 * @Author: wangkai
 * @Date: 2022-11-08 18:47:52
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-13 00:14:59
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\USER_APP\Inc\UserFunction.h
 * @Description:
 *
 * Copyright (c) 2022 by ${wangkai}, All Rights Reserved.
 */
#ifndef __USERFUNCTION
#define __USERFUNCTION
#include "EEROM_Dr.h"
#include "StdIO_Dr.h"
#include "modbus_host.h"
#include "SMD_Dr.h"
#include "malloc.h"
#include "ModBusIO_Board.h"
#include "PA3_Global.h"
typedef enum __POSTTHINGS_STATUS
{
    PA3_Command_Receive, //等待命令
    PA3_CheckSenor160,
    PA3_Move_TransportUnit,        //移动运输单元到指定位置
    PA3_Wait_TransportUnit_H,      //等待水平运动单元到位，这一步必须要等待到位
    PA3_Wait_TransportUnit_V,      //等待竖直运动单元到位，这一步必须要等待到位
    PA3_Move_TrackUnit,            //移动履带
    PA3_Wait_ContraLaser_Active,   //等待激光被压住
    PA3_Wait_ContraLaser_Inactive, //等待激光离开
    PA3_Stop_TrackUnit,
    PA3_Check_laserInTransport, //检查取物篓里面是否检测到物体
    PA3_Move_Transport_Portals, //移动运输单元到取物口
    PA3_Wait_HoldDoor,
    PA3_Wait_H_Portals, //等待竖直运动单元到位
    PA3_Down_Gate,
    PA3_Wait_Gate_Down,     //等待闸门完全降下
    PA3_Reach_Transport,    //伸出取物篓子
    PA3_Wait_Things_null,   //等待物物品被取出
    PA3_Back_TransportUnit, //收回取物篓
    PA3_Close_Gate,         //关闭闸门
    PA3_Check_Gate_CloseComplete,
    PA3_Post_Done,
    PA3_Post_Err,
    PA3_CheckStatus,
} POSTTHINGS_STATUS; //发物步骤
enum _MODBUDSLVERBUFF
{
    SLAVER_BOARD_ADDR,
    SLAVER_LOC_NO1,
    SLAVER_LOC_NO2,
    SLAVER_LOC_NO3,
    SLAVER_LOC_NO4,
    SLAVER_LOC_NO5,
    SLAVER_LOC_NO6,
    SLAVER_LOC_NO7,
    SLAVER_LOC_NO8,
    SLAVER_LOC_NO9,
    SLAVER_LOC_NO10,
    SLAVER_LOC_NO11,
    SLAVER_LOC_NO12,
    SLAVER_LOC_NO13,
    SLAVER_LOC_NO14,
    SLAVER_LOC_NO15,
    SLAVER_LOC_NO16,
    SLAVER_LOC_NO17,
    SLAVER_LOC_NO18,
    SLAVER_LOC_NO19,
    SLAVER_LOC_NO20,
    SLAVER_LOC_PORTAL,
    SLAVER_SMD_TARGET,
    SLAVER_MISSION_NUM = 101,

    SLAVER_MISSION_THINGDOWN,
    SLAVER_MISSION_COMPLETE,
		
};
	enum _MODBUDSLVERBUFF2{	
		SLAVER_Grating_NUM = 1,//光栅值
		SLAVER_Body_NUM = 2,//人体
		SLAVER_Lock_NUM = 3,//锁反馈
		SLAVER_Lock_Open = 4,//锁控制
		SLAVER_Light_CONTROL,//灯控制
	};
	
#endif