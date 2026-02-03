/*
 * @Author: OBKoro1
 * @Date: 2022-10-19 21:12:22
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-07 16:13:42
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\BOARD_DRIVE\Src\ModBusIO_Board.c
 * @Description:
 *
 * Copyright (c) 2022 by ${git_name_email}, All Rights Reserved.
 */

#include <misc.h>
#include <string.h>
#include <stm32f10x_tim.h>
#include <stm32f10x_usart.h>
#include <stm32f10x_rcc.h>
#include <stm32f10x_gpio.h>
#include "ModBusIO_Board.h"
#define MX485_TX_EN GPIO_WriteBit(GPIOA, GPIO_Pin_11, Bit_RESET)
#define MX485_TX_DISEN GPIO_WriteBit(GPIOA, GPIO_Pin_11, Bit_SET)
/**
 * @description:
 * @param {*}MobBus保持寄存器
 * @return {*}
 */
uint16_t Reg[200] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, //前十组TTL输入电平8*10=80
                     0,                            //寄存器编号10：作用控制直流电机，十个直流电机每次只能通电一个1/10
                     0,                            //垂直货道内部的直流电机控制口0/1
                     0,                            //寄存器编号12：作用控制取物口电磁锁 0/1
                     0,                            //读取到的垂直货道内部的货物传感器状态0/1s
                     0xffff,                       //当前步进电机编码器值
                     0xffff,                       //目标编码器值
                     0,                            //是的
                     0,
                     0,
                     0,
                     0,
                     0, 0};

const uint8_t auchCRCHi[] = {
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
    0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
    0x80, 0x41, 0x00, 0xC1, 0x81, 0x40};
/* CRC低位字节值表*/
const uint8_t auchCRCLo[] = {
    0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06,
    0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD,
    0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09,
    0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A,
    0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC, 0x14, 0xD4,
    0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
    0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3,
    0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
    0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A,
    0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29,
    0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED,
    0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
    0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60,
    0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67,
    0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F,
    0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
    0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E,
    0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
    0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71,
    0x70, 0xB0, 0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92,
    0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C,
    0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B,
    0x99, 0x59, 0x58, 0x98, 0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B,
    0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
    0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42,
    0x43, 0x83, 0x41, 0x81, 0x80, 0x40};

/*******************************************************************************
** 函数名称: crc16
** 功能描述: CRC16查表校验
** 参数说明: puchMsg: 需要校验的字符地址
**			 usDataLen: 校验的长度
** 返回说明: 16位校验码
** 创建人员: 王凯
** 创建日期: 2019-07-31
********************************************************************************/
uint16_t crc16(uint8_t *puchMsg, uint8_t usDataLen)
{
    uint8_t uchCRCHi = 0xFF; // 高CRC字节初始化
    uint8_t uchCRCLo = 0xFF; // 低CRC 字节初始化
    unsigned long uIndex;    // CRC循环中的索引

    while (usDataLen--) // 传输消息缓冲区
    {
        uIndex = uchCRCHi ^ *puchMsg++; // 计算CRC
        uchCRCHi = uchCRCLo ^ auchCRCHi[uIndex];
        uchCRCLo = auchCRCLo[uIndex];
    }

    return (uchCRCHi << 8 | uchCRCLo);
}
/**
 * @description: modbus的串口设计
 * @param {uint32_t} bsp:波特率
 * @return {*}
 */
void USART_Configuration(uint32_t bsp)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    USART_InitTypeDef USART_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE); //使能USART1，GPIOA时钟
                                                                                  // USART1_TX   GPIOA.9
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;                                     // PA.9
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; //复用推挽输出
    GPIO_Init(GPIOA, &GPIO_InitStructure);          //初始化GPIOA.9

    // USART1_RX	  GPIOA.10初始化
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;            // PA10
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入
    GPIO_Init(GPIOA, &GPIO_InitStructure);                //初始化GPIOA.10

    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 8; //抢占优先级3
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;        //子优先级3
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;           // IRQ通道使能
    NVIC_Init(&NVIC_InitStructure);                           //根据指定的参数初始化VIC寄存器

    // USART 初始化设置
    USART_InitStructure.USART_BaudRate = bsp;                                       //串口波特率
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;                     //字长为8位数据格式
    USART_InitStructure.USART_StopBits = USART_StopBits_1;                          //一个停止位
    USART_InitStructure.USART_Parity = USART_Parity_No;                             //无奇偶校验位
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //无硬件数据流控制
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;                 //收发模式

    USART_Init(USART1, &USART_InitStructure);      //初始化串口1
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE); //开启串口接受中断
    USART_Cmd(USART1, ENABLE);                     //使能串口1
}
/**
 * @Author: wangkai
 * @description:
 * @param {u32} bound
 * @return {*}
 * @EditTime: ${now_year}
 */
void Usart2_Init(u32 bound)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    /*config USART clock*/
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
    /*USART1 GPIO config*/
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; //复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; //复用开漏输入
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5; //抢占优先级3
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;        //子优先级3
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;           // IRQ通道使能
    NVIC_Init(&NVIC_InitStructure);                           //根据指定的参数初始化VIC寄存器

    /*USART1 mode Config*/
    USART_InitStructure.USART_BaudRate = bound;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART2, &USART_InitStructure);
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE); //开启串口接受中断
    USART_Cmd(USART2, ENABLE);
}
/**
 * @description:
 * @param {u32} bound
 * @return {*}
 */
void Usart3_Init(u32 bound)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE); // GPIOB时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);                      //串口3时钟使能

    USART_DeInit(USART3); //复位串口3
    // USART3_TX PB10
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10; // PB10
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; //复用推挽输出
    GPIO_Init(GPIOB, &GPIO_InitStructure);          //初始化PB10

    // USART3_RX PB11
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; //浮空输入
    GPIO_Init(GPIOB, &GPIO_InitStructure);                //初始化PB11

    USART_InitStructure.USART_BaudRate = bound;                                     //波特率一般设置为9600;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;                     //字长为8位数据格式
    USART_InitStructure.USART_StopBits = USART_StopBits_1;                          //一个停止位
    USART_InitStructure.USART_Parity = USART_Parity_No;                             //无奇偶校验位
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //无硬件数据流控制
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;                 //收发模式

    NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5; //抢占优先级3
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;        //子优先级3
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;           // IRQ通道使能
    NVIC_Init(&NVIC_InitStructure);                           //根据指定的参数初始化VIC寄存器

    /*USART1 mode Config*/
    USART_InitStructure.USART_BaudRate = bound;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART3, &USART_InitStructure);
    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE); //开启串口接受中断
    USART_Cmd(USART3, ENABLE);
}
/**
 * @Author: wangkai
 * @description:
 * @param {u32} bound
 * @return {*}
 * @EditTime: Date
 */
void Usart4_Init(u32 bound)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    USART_DeInit(UART4);                                    //复位串口4
    RCC_APB2PeriphClockCmd((RCC_APB2Periph_GPIOC), ENABLE); //打开串口GPIO的时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, ENABLE);   //打开串口外设的时钟
    //将Tx的GPIO配置为推挽复用模式:
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
    //将Rx的GPIO配置为浮空输入模式:
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = UART4_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5; //抢占优先级3
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;        //子优先级3
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;           // IRQ通道使能
    NVIC_Init(&NVIC_InitStructure);                           //根据指定的参数初始化VIC寄存器

    /*USART1 mode Config*/
    USART_InitStructure.USART_BaudRate = bound;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(UART4, &USART_InitStructure);
    USART_ITConfig(UART4, USART_IT_RXNE, ENABLE); //开启串口接受中断
    USART_Cmd(UART4, ENABLE);
}
/**
 * @description: 串口发送一个字节
 * @param {uint8_t} byte要发送的字节
 * @return {*}
 */
void Uart_SendByte(uint8_t byte)
{

    USART1->DR = (byte & (uint16_t)0x01FF);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET)
        ;
    USART_ClearFlag(USART1, USART_FLAG_TC);

    ////    GPIO_SetBits(GPIOC, GPIO_Pin_12);

    ////    UART4->DR = (byte & (uint16_t)0x01FF);
    ////    while (USART_GetFlagStatus(UART4, USART_FLAG_TC) == RESET)
    ////        ;
    ////    USART_ClearFlag(UART4, USART_FLAG_TC);
    ////    GPIO_ResetBits(GPIOC, GPIO_Pin_12);
}

/**
 * @description: 串口接收一个字节
 * @param {*}
 * @return {*}
 */
uint8_t Uart_ReceiveByte(void)
{
    static uint8_t ch = 0;
    ch = (USART1->DR);
    return ch;
    ////    static uint8_t ch = 0;
    ////    ch = (UART4->DR);
    ////    return ch;
}
/**
 * @description:作为从站接受到一阵数据后在操作系统下需要发送一个同步信号量
 * @Author: wangkai
 * @Date: 2022-11-07 16:13:41
 * @return {*}
 */
void ModBusSlaverRevComplete(void)
{
    // modbus.reflag = 1;
    BaseType_t xHigherPriorityTaskWoken;
    xSemaphoreGiveFromISR(BinarySem_ModbusSlave, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(BinarySem_ModbusSlave);
}
void bsp_StartHardTimer(uint8_t _CC, uint32_t _uiTimeOut, void *_pCallBack);
uint32_t SlaverCount = 35000000 / 115200;
///**
// * @description: 串口1中断函数
// * @param {*}
// * @return {*}
// */
void USART1_IRQHandler(void)
{
    uint8_t sbuf;
    if (USART_GetFlagStatus(USART1, USART_FLAG_ORE) != RESET) //如果发生了数据溢出错误，即上一个数据还未接收下一个数据jiu到来
    {
        Uart_ReceiveByte();                             //读取一次寄存器防止下一次溢出错误
        USART_ClearITPendingBit(USART1, USART_IT_RXNE); //清空接受中断标志
    }
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) //发生了一次串口接受中断
    {
        sbuf = USART1->DR;      //接受这个数据缓存
        if (modbus.reflag == 1) //如果这个时候上一帧还没有解析完，这个新的数据将不再接受
        {
            return;
        }
        modbus.rcbuf[modbus.recount++] = sbuf; //接受新的数据到接收缓冲区中
        bsp_StartHardTimer(2, SlaverCount, (void *)ModBusSlaverRevComplete);
        //        modbus.timout = 0;//新的数据来了之后，将会清空定时器里面的超时定时
        //        if (modbus.recount == 1)//如果是接受到某一帧的第一个数据，就开启定时
        //        {
        //            modbus.timrun = 1;//定时器开启的标志
        //        }
    }
}
// void USART1_IRQHandler(void)
//{
//    uint8_t sbuf;
//    if (USART_GetFlagStatus(USART1, USART_FLAG_ORE) != RESET)
//    {
//        Uart_ReceiveByte();
//        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
//    }
//    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
//    {
//        sbuf = USART1->DR;
//        if (modbus.reflag == 1)
//        {
//            return;
//        }
//        modbus.rcbuf[modbus.recount++] = sbuf;
//        modbus.timout = 0;
//        if (modbus.recount == 1)
//        {
//            modbus.timrun = 1;
//        }
//    }

//}
// void USART2_IRQHandler(void)
//{
//     uint8_t sbuf;
//     if (USART_GetFlagStatus(USART2, USART_FLAG_ORE) != RESET)
//     {
//         Uart_ReceiveByte();
//         USART_ClearITPendingBit(USART2, USART_IT_RXNE);
//     }
//     if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
//     {
//         sbuf = USART2->DR;
//         if (modbus.reflag == 1)
//         {
//             return;
//         }
//         modbus.rcbuf[modbus.recount++] = sbuf;
//         modbus.timout = 0;
//         if (modbus.recount == 1)
//         {
//             modbus.timrun = 1;
//         }
//     }

//}
// void USART3_IRQHandler(void)
//{
//    uint8_t sbuf;
//    if (USART_GetFlagStatus(USART3, USART_FLAG_ORE) != RESET)
//    {
//        Uart_ReceiveByte();
//        USART_ClearITPendingBit(USART3, USART_IT_RXNE);
//    }
//    if (USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
//    {
//        sbuf = USART3->DR;
//        if (modbus.reflag == 1)
//        {
//            return;
//        }
//        modbus.rcbuf[modbus.recount++] = sbuf;
//        modbus.timout = 0;
//        if (modbus.recount == 1)
//        {
//            modbus.timrun = 1;
//        }
//    }
//}

// void UART4_IRQHandler(void)
//{
//     uint8_t sbuf;
//     if (USART_GetFlagStatus(UART4, USART_FLAG_ORE) != RESET)
//     {
//         Uart_ReceiveByte();
//         USART_ClearITPendingBit(UART4, USART_IT_RXNE);
//     }
//     if (USART_GetITStatus(UART4, USART_IT_RXNE) != RESET)
//     {
//         sbuf = UART4->DR;
//         if (modbus.reflag == 1)
//         {
//             return;
//         }
//         modbus.rcbuf[modbus.recount++] = sbuf;
//         modbus.timout = 0;
//         if (modbus.recount == 1)
//         {
//             modbus.timrun = 1;
//         }
//     }
// }
void MX485CTRconfig()
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); //使能PB,PE端口时钟

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;        // LED0-->PB.5 端口配置
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;  //推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // IO口速度为50MHz
    GPIO_Init(GPIOA, &GPIO_InitStructure);            //根据设定参数初始化GPIOB.5
    GPIO_ResetBits(GPIOA, GPIO_Pin_11);               // PB.5 输出高

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // IO口速度为50MHz
    GPIO_Init(GPIOC, &GPIO_InitStructure);
    GPIO_ResetBits(GPIOC, GPIO_Pin_12);
}
MODBUS modbus;
/*******************************************************************************
** 函数名称: Mosbus_Init
** 功能描述: MOdbus初始化设置
** 参数说明: None
** 返回说明: None
** 创建人员: 王凯
** 创建日期: 2019-07-31
********************************************************************************/
void TIM2_Int_Init(uint32_t period, uint16_t prescaler);

void Mosbus_Init(void)
{
    memset(Reg, 0, sizeof(Reg));
    // Usart4_Init(9600);
    USART_Configuration(115200);
    // MX485CTRconfig();
    // TIM2_Int_Init(72 - 1, 1000);
    modbus.myadd = 2;  //本从设备的地址
    modbus.timrun = 0; // MODbus定时器停止计时
    printf("ModBusSlave is Ready,TheBoardAddr is %d,Boud is 115.2K.\r\n", modbus.myadd);
}
/*******************************************************************************
** 函数名称: Modbud_fun3
** 功能描述: 3号功能码，读取寄存器的值
** 参数说明: None
** 返回说明: None
** 创建人员: 王凯
** 创建日期: 2019-07-31
********************************************************************************/
void Modbud_fun3(void) // 3号功能码处理  ---主机要读取本从机的寄存器
{
    uint16_t Regadd;
    uint16_t Reglen;
    uint16_t byte;
    uint16_t i, j;
    uint16_t crc;
    Regadd = modbus.rcbuf[2] * 256 + modbus.rcbuf[3]; //得到要读取的寄存器的首地址
    Reglen = modbus.rcbuf[4] * 256 + modbus.rcbuf[5]; //得到要读取的寄存器的数量
    i = 0;

    modbus.Sendbuf[i++] = modbus.myadd; //本设备地址
    modbus.Sendbuf[i++] = 0x03;         //功能码
    byte = Reglen * 2;                  //要返回的数据字节数
                                        // modbus.Sendbuf[i++]=byte/256;  //
    modbus.Sendbuf[i++] = byte % 256;

    for (j = 0; j < Reglen; j++)
    {
        modbus.Sendbuf[i++] = Reg[Regadd + j] / 256;
        modbus.Sendbuf[i++] = Reg[Regadd + j] % 256;
    }
    crc = crc16(modbus.Sendbuf, i);
    modbus.Sendbuf[i++] = crc / 256; //
    modbus.Sendbuf[i++] = crc % 256;

    for (j = 0; j < i; j++)
    {

        Uart_SendByte(modbus.Sendbuf[j]);
    }
}

/*******************************************************************************
** 函数名称: Modbud_fun6
** 功能描述: 6号功能码，修改寄存器的值
** 参数说明: None
** 返回说明: None
** 创建人员: 王凯
** 创建日期: 2019-07-31
********************************************************************************/
void Modbud_fun6(void) // 6号功能码处理
{
    uint16_t Regadd;
    uint16_t val;
    uint16_t i, crc, j;
    i = 0;
    Regadd = modbus.rcbuf[2] * 256 + modbus.rcbuf[3]; //得到要修改的地址
    val = modbus.rcbuf[4] * 256 + modbus.rcbuf[5];    //修改后的值
    Reg[Regadd] = val;                                //修改本设备相应的寄存器
    //以下为回应主机
    modbus.Sendbuf[i++] = modbus.myadd; //本设备地址
    modbus.Sendbuf[i++] = 0x06;         //功能码
    modbus.Sendbuf[i++] = Regadd / 256;
    modbus.Sendbuf[i++] = Regadd % 256;
    modbus.Sendbuf[i++] = val / 256;
    modbus.Sendbuf[i++] = val % 256;
    crc = crc16(modbus.Sendbuf, i);
    modbus.Sendbuf[i++] = crc / 256;
    modbus.Sendbuf[i++] = crc % 256;

    for (j = 0; j < i; j++)
    {
        Uart_SendByte(modbus.Sendbuf[j]);
    }
}

/*******************************************************************************
** 函数名称: Mosbus_Event
** 功能描述: ModBus处理函数
** 参数说明: None
** 返回说明: None
** 创建人员: 王凯
** 创建日期: 2019-07-31
********************************************************************************/
void Mosbus_Event(void)
{
    uint16_t crc;
    uint16_t rccrc;
    // if (modbus.reflag == 0) //收到MODbus的数据包
    // {
    //     return;
    // }
    crc = crc16(&modbus.rcbuf[0], modbus.recount - 2);                                 //计算校验码
    rccrc = modbus.rcbuf[modbus.recount - 2] * 256 + modbus.rcbuf[modbus.recount - 1]; //收到的校验码
    if (crc == rccrc)                                                                  //数据包符号CRC校验规则
    {
        if (modbus.rcbuf[0] == modbus.myadd) //确认数据包是否是发给本设备的
        {
            switch (modbus.rcbuf[1]) //分析功能码
            {
            case 0:
                break;
            case 1:
                break;
            case 2:
                break;
            case 3:
            {
                Modbud_fun3();
                break; // 3号功能码处理
            }
            case 4:
                break;
            case 5:
                break;
            case 6:
                Modbud_fun6();
                break; // 6号功能码处理
            case 7:
                break;
            case 10:
                break;
                //....
            }
        }
        else if (modbus.rcbuf[0] == 0) //广播地址
        {
        }
    }
    modbus.recount = 0; //
    modbus.reflag = 0;
}

void TIM2_Int_Init(uint32_t period, uint16_t prescaler)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE); //时钟使能

    TIM_TimeBaseStructure.TIM_Period = period;                  //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	 计数到5000为500ms
    TIM_TimeBaseStructure.TIM_Prescaler = prescaler;            //设置用来作为TIMx时钟频率除数的预分频值  10Khz的计数频率
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;                //设置时钟分割:TDTS = Tck_tim
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; // TIM向上计数模式
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);             //根据TIM_TimeBaseInitStruct中指定的参数初始化TIMx的时间基数单位

    TIM_ITConfig( //使能或者失能指定的TIM中断
        TIM2,     // TIM2
        TIM_IT_Update,
        ENABLE //使能
    );
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;           // TIM3中断
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; //先占优先级0级
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;        //从优先级3级
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;           // IRQ通道被使能
    NVIC_Init(&NVIC_InitStructure);                           //根据NVIC_InitStruct中指定的参数初始化外设NVIC寄存器

    TIM_Cmd(TIM2, ENABLE); //使能TIMx外设
}

// void TIM2_IRQHandler() //定时器2的中断服务子函数  1ms一次中断
//{
//     uint8_t st;
//     st = TIM_GetFlagStatus(TIM2, TIM_FLAG_Update);
//     if (st == SET)
//     {
//         TIM_ClearFlag(TIM2, TIM_FLAG_Update);
//         if (modbus.timrun != 0)
//         {
//             modbus.timout++;
//             if (modbus.timout >= 4) //间隔时间达到了时间
//             {
//                 modbus.timrun = 0; //关闭定时器--停止定时
//                 modbus.reflag = 1; //收到一帧数据
//             }
//         }
//     }
// }

// void TIM2_IRQHandler() //定时器2的中断服务子函数  1ms一次中断
//{
//     uint8_t st;
//     st = TIM_GetFlagStatus(TIM2, TIM_FLAG_Update);
//     if (st == SET)
//     {
//         TIM_ClearFlag(TIM2, TIM_FLAG_Update);
//         if (modbus.timrun != 0)
//         {
//             modbus.timout++;
//             if (modbus.timout >= 4) //间隔时间达到了时间
//             {
//                 modbus.timrun = 0; //关闭定时器--停止定时
//                 modbus.reflag = 1; //收到一帧数据
//             }
//         }
//     }
// }
