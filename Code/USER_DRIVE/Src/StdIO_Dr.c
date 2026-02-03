/*
 * @Author: error: git config user.name && git config user.email & please set dead value or install git
 * @Date: 2022-09-29 15:40:07
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-03 17:49:33
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\USER_DRIVE\Src\StdIO_Dr.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "StdIO_Dr.h"
void Board_IO_Init(void)
{
    StdIO_OutPut_Init();
	StdIO_InPut_Init();
	InputIO_Exit_Init();
}
void Board_LEDRun_ON(void)
{
    BOARD_RUN_ON;
}
void Board_LEDRun_OFF(void)
{
    BOARD_RUN_OFF;
}
void Board_LEDWAR_ON(void)
{
    BOARD_WAR_ON;
}
/// @brief 
/// @param  
void Board_LEDWAR_OFF(void)
{
    BOARD_WAR_OFF;
}
void Board_LEDERR_ON(void)
{
    BOARD_ERR_ON;
}
void Board_LEDERR_OFF(void)
{
    BOARD_ERR_OFF;
}


void Board_BEEP_ON(void)
{
    BOARD_BEEP_ON;
}
void Board_BEEP_OFF(void)
{
    BOARD_BEEP_OFF;
}

void PA3_Light_ON()
{
	SOURCE_MOS1_ON;
}
void PA3_Light_OFF()
{
	SOURCE_MOS1_OFF;
}
void PA3_LOCK_ON()
{
	REALY1_ON;
	REALY2_ON;
}
void PA3_LOCK_OFF()
{
	REALY1_OFF;
	REALY2_OFF;
}
void PA3_STDIO_init()
{
	PA3_Light_OFF();
	PA3_LOCK_ON();
}
//光栅发送
void Grating_Send(void)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_8,0);
	GPIO_WriteBit(GPIOB,GPIO_Pin_8,1);
}
//光栅接收
uint8_t Grating_Read(void)
{
	uint8_t read_success=0;
	static uint16_t Grating_Down=1;
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5)==1)
	{
		Grating_Down=0;
		read_success=0;
	}
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5)==0 && Grating_Down==0)
	{
		Grating_Down=1;
		read_success=1;
	}
	return read_success;
}
//人体接收
uint8_t Body_Read(void)
{
	uint8_t Body=0;
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4)==0)
	{
		Body=1;
	}
	return Body;
}
//锁控接收
uint8_t Lock_Read(void)
{
	uint8_t Lock=0;
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6)==0)
	{
		Lock=1;//是关闭的
	}
	return Lock;
}
//开锁
 void Lock_Open(void)
{
	//	if(Lock_Read()==1)
	{
		GPIO_WriteBit(GPIOB,GPIO_Pin_6,0);
		GPIO_WriteBit(GPIOB,GPIO_Pin_6,1);
		vTaskDelay(150);
		GPIO_WriteBit(GPIOB,GPIO_Pin_6,0);
				vTaskDelay(150);

	}
}
