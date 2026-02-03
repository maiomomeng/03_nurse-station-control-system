/***
 * @Author: wangkai
 * @Date: 2022-10-19 21:12:22
 * @LastEditors: wangkai
 * @LastEditTime: 2022-10-29 23:33:19
 * @FilePath: \PA3_Master_STM32f1VE\Code\USER_APP\Inc\Thread.h
 * @Description:
 * @
 * @Copyright (c) 2022 by wangkai, All Rights Reserved.
 */
/*
 * @Descripttion:
 * @version:
 * @Author: wangkai
 * @Date: 2021-01-11 15:04:32
 * @LastEditors: wangkai
 * @LastEditTime: 2021-01-13 15:52:42
 */
#ifndef __THREAD
#define __THREAD
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "ModBusIO_Board.h"
#include "EEROM_Dr.h"
#include "StdIO_Dr.h"
typedef enum __MD_MISSION_TYPE
{
    MD_SEND,
    MD_READ,
} MD_MISSION_TYPE;
/// @brief
typedef struct __MODBUS_MISSION
{
    MD_MISSION_TYPE MD_MissionType;
    uint8_t MD_SlaveAddr;
		uint8_t num;
    uint16_t MD_RegisterAddr;
    uint32_t MD_Value;

} MODBUS_MISSION;                               // modbus主站任务
extern SemaphoreHandle_t BinarySem_ModbusSlave; //二值信号量句柄
extern SemaphoreHandle_t BinarySMD_StepCallback;
extern SemaphoreHandle_t BinarySem_ModbusMaster;
extern SemaphoreHandle_t BinarySem_MdMasterSendSucess;
extern SemaphoreHandle_t BinarySem_Laser;

//开始线程
#define START_TASK_PRIO 1              //任务优先级
#define START_STK_SIZE 256             //任务堆栈大小
extern TaskHandle_t StartTask_Handler; //任务句柄
void start_task(void *pvParameters);   //任务函数

//信号LED/BEEP等的任务函数
#define SIGNAL_THREAD_PRIO 2
#define SIGNAL_THREAD_SIZE 256
extern TaskHandle_t SignalThread_Handler;
void Signal_Thread(void *pvParameters);

//电机运行线程
#define STEPMOTOR_THREAD_PRIO 17
#define STEPMOTOR_THREAD_SIZE 256
extern TaskHandle_t StepmotorThread_Handler;
void Stepmotor_Thread(void *pvParameters);
// modbus通信线程
#define MODBUS_THREAD_PRIO 13
#define MODBUS_THREAD_SIZE 256
extern TaskHandle_t ModbusThread_Handler;
void Modbus_Thread(void *pvParameters);
// modbus主站线程
#define MODBUS_MASTER_THREAD_PRIO 9
#define MODBUS_MASTER_THREAD_SIZE 256
extern TaskHandle_t ModbusMasterThread_Handler;
void Modbus_Master_Thread(void *pvParameters);
//主体任务进程
#define MAIN_THREAD_PRIO 12
#define MAIN_THREAD_SIZE 256
extern TaskHandle_t MainThread_Handler;
void Main_Thread(void *pvParameters);

#endif // !1
