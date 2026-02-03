/*** 
 * @Author: wangkai
 * @Date: 2022-10-19 21:12:22
 * @LastEditors: wangkai
 * @LastEditTime: 2022-10-29 23:32:52
 * @FilePath: \PA3_Master_STM32f1VE\Code\BOARD_DRIVE\Inc\EEROMIO_Board.h
 * @Description: 
 * @
 * @Copyright (c) 2022 by wangkai, All Rights Reserved. 
 */
/*
 * @Descripttion: 
 * @version: 
 * @Author: wangkai
 * @Date: 2021-01-11 15:26:38
 * @LastEditors: wangkai
 * @LastEditTime: 2021-01-15 16:32:37
 */
#ifndef __EEROMIO
#define __EEROMIO
#include "sys.h"
#include "delay.h"
//IO方向设置
#define SDA_IN()  {GPIOC->CRL&=0XFFFF0FFF;GPIOC->CRL|=8<<12;}
#define SDA_OUT() {GPIOC->CRL&=0XFFFF0FFF;GPIOC->CRL|=3<<12;}

//IO操作函数
#define IIC_SCL    PAout(1) // SCL
#define IIC_SDA    PCout(3) // SDA	 
#define READ_SDA   PCin(3)  // 输入SDA 

//IIC所有操作函数
void IIC_Init(void);                //初始化IIC的IO口
void IIC_Start(void);				//发送IIC开始信号
void IIC_Stop(void);	  			//发送IIC停止信号
void IIC_Send_Byte(u8 txd);			//IIC发送一个字节
u8 IIC_Read_Byte(unsigned char ack);//IIC读取一个字节
u8 IIC_Wait_Ack(void); 				//IIC等待ACK信号
void IIC_Ack(void);					//IIC发送ACK信号
void IIC_NAck(void);				//IIC不发送ACK信号

void IIC_Write_One_Byte(u8 daddr, u8 addr, u8 data);
u8 IIC_Read_One_Byte(u8 daddr, u8 addr);


#endif // !__EEROMIO


