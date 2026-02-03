/*
 * @Descripttion: 
 * @version: 
 * @Author: wangkai
 * @Date: 2021-01-05 15:39:17
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-03 17:50:27
 */
#include "sys.h"

//THUMB指令不支持汇编内联
//采用如下方法实现执行汇编指令WFI  
void WFI_SET(void)
{
	__ASM volatile("wfi");		  
}
//关闭所有中断
void INTX_DISABLE(void)
{		  
	__ASM volatile("cpsid i");
}
//开启所有中断
void INTX_ENABLE(void)
{
	__ASM volatile("cpsie i");		  
}
//设置栈顶地址
//addr:栈顶地址
__asm void MSR_MSP(u32 addr) 
{
    MSR MSP, r0 			//set Main Stack value
    BX r14
}
uint8_t DataChange8(uint8_t data)
{
	uint8_t TempData = 0;
	for (uint8_t i = 0; i < 8; i++)
	{
		TempData |= ((data & (0x01 << i)) >> i) << (7 - i);
	}
	return TempData;
}

