/*
 * @Descripttion:线程任务函数
 * @version:
 * @Author: wangkai
 * @Date: 2021-01-11 15:03:59
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-11 15:10:20
 */
#include "Thread.h"
#include "StdIO_Dr.h"
#include <string.h>
#include "modbus_host.h"
#include "SMD_Board.h"
#include "UserFunction.h"
/// @brief 信号量句柄
SemaphoreHandle_t BinarySMD_StepCallback; //电机定时器信号量
SemaphoreHandle_t BinarySem_ModbusSlave;  // modbus从站信号量  用于同步接受和解析
SemaphoreHandle_t BinarySem_ModbusMaster; // modbus主站信号量，用于接受回应帧的同步

SemaphoreHandle_t BinarySem_MdMasterSendSucess; // modbus主站信号量，用于接受回应帧的同步

SemaphoreHandle_t BinarySem_Laser;
/// @brief 任务句柄
TaskHandle_t StartTask_Handler; //
TaskHandle_t Stepmotor_Thread_Handler;
TaskHandle_t SignalThread_Handler;
TaskHandle_t ModbusThread_Handler;
TaskHandle_t ModbusMasterThread_Handler;
TaskHandle_t MainThread_Handler;
void start_task(void *pvParameters)
{
	taskENTER_CRITICAL();							   //进入临界区
	BinarySMD_StepCallback = xSemaphoreCreateBinary(); //创建电机信号量
	BinarySem_ModbusSlave = xSemaphoreCreateBinary();  //创建电机二值信号量
	BinarySem_ModbusMaster = xSemaphoreCreateBinary();
	BinarySem_MdMasterSendSucess = xSemaphoreCreateBinary();
	BinarySem_Laser = xSemaphoreCreateBinary();
	xTaskCreate((TaskFunction_t)Modbus_Thread,
				(const char *)"Modbus_Thread",
				(uint16_t)MODBUS_THREAD_SIZE,
				(void *)NULL,
				(UBaseType_t)MODBUS_THREAD_PRIO,
				(TaskHandle_t *)&ModbusThread_Handler);
	//
	xTaskCreate((TaskFunction_t)Modbus_Master_Thread,
				(const char *)"Modbus_Master_Thread",
				(uint16_t)MODBUS_MASTER_THREAD_SIZE,
				(void *)NULL,
				(UBaseType_t)MODBUS_MASTER_THREAD_PRIO,
				(TaskHandle_t *)&ModbusMasterThread_Handler);

	xTaskCreate((TaskFunction_t)Signal_Thread,
				(const char *)"Signal_Thread",
				(uint16_t)SIGNAL_THREAD_SIZE,
				(void *)NULL,
				(UBaseType_t)SIGNAL_THREAD_PRIO,
				(TaskHandle_t *)&SignalThread_Handler);

//	xTaskCreate((TaskFunction_t)Stepmotor_Thread,
//				(const char *)"Stepmotor_Thread",
//				(uint16_t)STEPMOTOR_THREAD_SIZE,
//				(void *)NULL,
//				(UBaseType_t)STEPMOTOR_THREAD_PRIO,
//				(TaskHandle_t *)&Stepmotor_Thread_Handler);

	xTaskCreate((TaskFunction_t)Main_Thread,
				(const char *)"Main_Thread",
				(uint16_t)MAIN_THREAD_SIZE,
				(void *)NULL,
				(UBaseType_t)MAIN_THREAD_PRIO,
				(TaskHandle_t *)&MainThread_Handler);

	vTaskDelete(StartTask_Handler); //
	taskEXIT_CRITICAL();			//
}

bool VTaskNoteMdMaster10H(MD_MISSION_TYPE msType,  uint16_t regaddr, uint8_t num, uint32_t regVal)
{
    static MODBUS_MISSION mission;
    BaseType_t err = pdFALSE;
    mission.MD_MissionType = msType;
    mission.num = num;
    mission.MD_RegisterAddr = regaddr;
    mission.MD_Value = regVal;
    xTaskNotify((TaskHandle_t)ModbusMasterThread_Handler, //接收任务通知的任务句柄
                (uint32_t)&mission,                       //任务通知值
                (eNotifyAction)eSetValueWithOverwrite);   //覆写的方式发送任务通知

    err = xSemaphoreTake(BinarySem_MdMasterSendSucess, 1000); //获取信号量
    if (err == pdFALSE)
    {
        return false;
    }
    else
    {
        return true;
    }
}


FINDZEROSTATUS StepMotor_FindZero(float VFindzero);
uint32_t loction = 500;
/**
 * @description:电机运动线程
 * @Author: wangkai
 * @Date: 2022-11-07 14:15:51
 * @param {void} *pvParameters
 * @return {*}
 */
MODBUS_MISSION SMD57_FindZERO;
void Stepmotor_Thread(void *pvParameters)
{
	// DIRECTION SMD_Direction = POSITIVE;
	vTaskDelay(3000);

	SMD57_FindZERO.MD_MissionType = MD_SEND;
	SMD57_FindZERO.MD_SlaveAddr = 25;
	SMD57_FindZERO.MD_RegisterAddr = 0x27;
	SMD57_FindZERO.MD_Value = 0x10;
	xTaskNotify((TaskHandle_t)ModbusMasterThread_Handler,		 //接收任务通知的任务句柄
				(uint32_t)&SMD57_FindZERO,						 //任务通知值
				(eNotifyAction)eSetValueWithOverwrite);			 //覆写的方式发送任务通知
	xSemaphoreTake(BinarySem_MdMasterSendSucess, portMAX_DELAY); //获取信号量
	vTaskDelay(3000);

	StepMotor_FindZero(1); //垂直单元找零

	// uint32_t Test1 = loction;
	uint32_t NotifyValue;
	BaseType_t err;

	while (1)
	{
		// err = xTaskNotifyWait((uint32_t)0x00,			  //进入函数的时候不清除任务bit
		// 					  (uint32_t)0xffffffffUL,	  //退出函数的时候清除所有的bit
		// 					  (uint32_t *)&NotifyValue,	  //保存任务通知值
		// 					  (TickType_t)portMAX_DELAY); //阻塞时间
		// if (err == pdTRUE)								  //获取任务通知成功
		// {
		// 	if (NotifyValue == 9999)
		// 	{
		// 		// Board_BEEP_ON();
		// 	}
		if (PA3_SMD_H.AbsLotion != PA3_SMD_H.TargetLoction)
		{
			if (PA3_SMD_H.AbsLotion < PA3_SMD_H.TargetLoction)
			{
				if (PA3_SMD_H.TargetLoction - PA3_SMD_H.AbsLotion > 4800)
				{
					StepMotor_Move_Trapezoid(0.05, 10, 300, POSITIVE, PA3_SMD_H.TargetLoction - PA3_SMD_H.AbsLotion);
				}
				else
				{
					StepMotor_Move_Trapezoid(1, 8, 200, POSITIVE, PA3_SMD_H.TargetLoction - PA3_SMD_H.AbsLotion);
				}
			}
			else
			{
				if (PA3_SMD_H.AbsLotion - PA3_SMD_H.TargetLoction > 4800)
				{

					StepMotor_Move_Trapezoid(0.05, 10, 300, NEGATIVE, PA3_SMD_H.AbsLotion - PA3_SMD_H.TargetLoction);
				}
				else
				{
					StepMotor_Move_Trapezoid(1, 8, 200, NEGATIVE, PA3_SMD_H.AbsLotion - PA3_SMD_H.TargetLoction);
				}
			}
		}
		vTaskDelay(10);
	}
}

/**
 * @description: 板载信号线程
 * @Author: wangkai
 * @Date: 2022-11-07 14:18:01
 * @param {void} *pvParameters
 * @return {*}
 */

void Signal_Thread(void *pvParameters)
{
	while (1)
	{
		Board_LEDRun_ON();
		//Board_BEEP_ON();
		vTaskDelay(100);
		//Board_BEEP_OFF();
		Board_LEDRun_OFF();
		vTaskDelay(500);
			

			//	MODH_WriteParam_10H(8, 5, (uint8_t*)buff_Light2);

	}
}

/**
 * @description: modbus从站线程
 * @Author: wangkai
 * @Date: 2022-11-07 14:43:37
 * @param {void} *pvParameters
 * @return {*}
 */
/*uint8_t buff_Light_BLUE[15]={0,1,0,2,0,3,0,10,0,255};
//uint8_t buff_Light_BLUE[15]={0,0,0,0,0,0,0,0,0,255};
uint8_t buff_Light_YELLOW[15]={0,255,0,200,0,0,0,0,0,0};
uint8_t buff_Light_RED[15]={0,255,0,0,0,0,0,0,0,0};*/
uint8_t buff_Light_BLUE[15]={0,1,0,3,0,3,0,10,0,255};
uint8_t buff_Light_YELLOW[15]={0,255,0,200,0,0,0,0,0,0};
uint8_t buff_Light_RED[15]={0,2,0,1,0,100,0,100,0,255};
//uint8_t buff_Light_RED[15]={0,1,0,1,0,10,0,10,0,255};
void Modbus_Thread(void *pvParameters)
{
	modbus.myadd = 1;							 //主控制板作为从站而言一直是地址1
	vTaskDelay(1000);
	VTaskNoteMdMaster10H(MD_SEND,  8, 5, (uint32_t)buff_Light_BLUE);
	while (1)
	{
		xSemaphoreTake(BinarySem_ModbusSlave, portMAX_DELAY); //串口中断中收到一个数据包
		Mosbus_Event();										  //处理modbus信息包
		if(Reg[SLAVER_Light_CONTROL]==1)//黄色常亮
		{
		  VTaskNoteMdMaster10H(MD_SEND,  0, 4, (uint32_t)buff_Light_YELLOW);
						Reg[SLAVER_Light_CONTROL]=0;

		}
		else if(Reg[SLAVER_Light_CONTROL]==2)//红色长常量
		{
			VTaskNoteMdMaster10H(MD_SEND,  8, 5, (uint32_t)buff_Light_RED);
			Reg[SLAVER_Light_CONTROL]=0;

		}
		else if(Reg[SLAVER_Light_CONTROL]==3)
		{
			VTaskNoteMdMaster10H(MD_SEND,  8, 5, (uint32_t)buff_Light_BLUE);
			Reg[SLAVER_Light_CONTROL]=0;
		}
		if(Reg[SLAVER_Lock_Open]==1)
		{
			Lock_Open();
			Reg[SLAVER_Lock_Open]=0;
		}
		
	}
}

/**
 * @description: Modbus主站线程
 * @Author: wangkai
 * @Date: 2022-11-07 16:02:31
 * @param {void} *pvParameters
 * @return {*}
 */
void Modbus_Master_Thread(void *pvParameters)
{
	static MODBUS_MISSION *ModBus_Mission;
	static uint32_t NoticeReceive = 0;
	BaseType_t err;

	while (1)
	{
		err = xTaskNotifyWait((uint32_t)0x00,			  //进入函数的时候不清除任务bit
							  (uint32_t)0xffffffffUL,	  //退出函数的时候清除所有的bit
							  (uint32_t *)&NoticeReceive, //保存任务通知值
							  (TickType_t)portMAX_DELAY); //阻塞时间
		if (err == pdTRUE)								  //获取任务通知成功
		{
			ModBus_Mission = (MODBUS_MISSION *)NoticeReceive;
			if (ModBus_Mission->MD_MissionType == MD_SEND)
			{

				if (1 == MODH_WriteParam_10H(ModBus_Mission->MD_RegisterAddr, ModBus_Mission->num, (uint8_t*)ModBus_Mission->MD_Value))
				{
					xSemaphoreGive(BinarySem_MdMasterSendSucess);
				}
			}
			else if (ModBus_Mission->MD_MissionType == MD_READ)
			{
				if (1 == MODH_ReadParam_03H(ModBus_Mission->MD_SlaveAddr, ModBus_Mission->MD_RegisterAddr, 1))
				{
					xSemaphoreGive(BinarySem_MdMasterSendSucess);
				}
			}
		}
		vTaskDelay(10);
	}
}
void PA3_Post_Process();
void Main_Thread(void *pvParameters)
{
	static uint16_t FullCheck=0;
	while (1)
	{
//		PA3_Post_Process();
//		//MODH_ReadParam_03H(25, 7, 1);
		//读取人体
		Reg[SLAVER_Body_NUM]=Body_Read();
		//读取锁的状态
		Reg[SLAVER_Lock_NUM]=Lock_Read();
		//掉落读取
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5)==0 )
		{
			FullCheck++;
		}
		else
		{
			FullCheck=0;
		}
		if(FullCheck>=300)
		{
			Reg[6]=1;
		}
		else
		{
			Reg[6]=0;
		}
		//开锁
//		if(Reg[SLAVER_Lock_Open]==1)
//		{
//			Lock_Open();
//			Reg[SLAVER_Lock_Open]=0;
//		}
		vTaskDelay(10);
	}
}
