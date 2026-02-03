/*
 * @Descripttion:
 * @version:
 * @Author: wangkai
 * @Date: 2021-01-12 15:06:58
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-09 23:26:47
 */
#ifndef __MODBUSIO_B
#define __MODBUSIO_B
#include <misc.h>
#include "Thread.h"
typedef struct
{
    uint8_t myadd;        //本设备的地址
    uint8_t rcbuf[500];   // MODBUS接收缓冲区
    uint16_t timout;      // MODbus的数据断续时间
    uint8_t recount;      // MODbus端口已经收到的数据个数
    uint8_t timrun;       // MODbus定时器是否计时的标志
    uint8_t reflag;       //收到一帧数据的标志
    uint8_t Sendbuf[500]; // MODbus发送缓冲区

} MODBUS;
extern MODBUS modbus;
extern uint16_t Reg[200];
void Mosbus_Init(void);
void Modbud_fun3(void); // 3号功能码处理  ---主机要读取本从机的寄存器
void Modbud_fun6(void); // 6号功能码处理
void Mosbus_Event(void);
void USART_Configuration(uint32_t bsp);

void TIM2_Int_Init(uint32_t period, uint16_t prescaler);
void Uart_SendByte(uint8_t byte);
void Mosbus_Init(void);
void Usart2_Init(u32 bound);

#endif // !__MODBUSIO_B
