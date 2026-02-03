/*
 * @Author: wangkai
 * @Date: 2022-11-08 18:47:31
 * @LastEditors: wangkai
 * @LastEditTime: 2022-11-13 00:13:51
 * @FilePath: \Projecte:\CodeHub\ProjectSourceCode\PA3_Master_STM32f1VE\Code\USER_APP\Src\UserFunction.c
 * @Description:
 *
 * Copyright (c) 2022 by ${wangkai}, All Rights Reserved.
 */
#include "UserFunction.h"
#include "Thread.h"
/**
 * @description:通知ModbusMasterThread线程发送modbus主站命令的函数
 * 这个函数会接受ModbusMasterThread发送
 * @Author: wangkai
 * @Date: 2022-11-11 12:48:06
 * @param {MD_MISSION_TYPE} msType需要发送的命令类型
 * @param {uint8_t} addr：需要接受的从站地址
 * @param {uint16_t} regaddr：寄存器地址
 * @param {short} regVal：值，如果是读取命令，这个值任意都可以
 * @return {bool}成功：true   失败：false。
 */
bool VTaskNoteMdMaster(MD_MISSION_TYPE msType, uint8_t addr, uint16_t regaddr, short regVal)
{
    static MODBUS_MISSION mission;
    BaseType_t err = pdFALSE;
    mission.MD_MissionType = msType;
    mission.MD_SlaveAddr = addr;
    mission.MD_RegisterAddr = regaddr;
    mission.MD_Value = regVal;
    xTaskNotify((TaskHandle_t)ModbusMasterThread_Handler, //接收任务通知的任务句柄
                (uint32_t)&mission,                       //任务通知值
                (eNotifyAction)eSetValueWithOverwrite);   //覆写的方式发送任务通知

    err = xSemaphoreTake(BinarySem_MdMasterSendSucess, portMAX_DELAY); //获取信号量
    if (err == pdFALSE)
    {
        return false;
    }
    else
    {
        return true;
    }
}
POSTTHINGS_STATUS PA3_PostThing_Status = PA3_Command_Receive; //定义发物初始流程
/**
 * @description:
 * @Author: wangkai
 * @Date: 2022-11-12 21:54:59
 * @return {*}
 */
void PA3_Post_Process()
{
    switch (PA3_PostThing_Status)
    {
    case PA3_Command_Receive: //接受命令，命令通过reg101寄存器由上位机发送过来
    {
        if (Reg[SLAVER_MISSION_NUM] != 0 && Reg[SLAVER_MISSION_NUM] <= PA3_NUMBER_LIMIT) //如果101寄存器被有效触发
        {
            PA3_PostThing_Status = PA3_Move_TransportUnit; //更改状态为”移动运输单元“
        }
        else
        {
            Reg[SLAVER_MISSION_NUM] = 0;              //清空101寄存器
            PA3_PostThing_Status = PA3_CheckSenor160; //更改状态依旧是等待命令
            vTaskDelay(10);                           //释放线程
        }
        break;
    }
    case PA3_CheckSenor160:
    {
        static uint8_t SenorAddr = 0;
        if (Reg[SLAVER_MISSION_NUM] != 0 && Reg[SLAVER_MISSION_NUM] <= PA3_NUMBER_LIMIT) //如果101寄存器被有效触发
        {
            PA3_PostThing_Status = PA3_Command_Receive;
        }
        else
        {
            if (SenorAddr <= PA3_NUMBER_LIMIT)
            {
                SenorAddr++;
            }
            if (SenorAddr > PA3_NUMBER_LIMIT)
            {
                SenorAddr = 1;
            }
            if (true == VTaskNoteMdMaster(MD_READ, SenorAddr, 3, 0xff))
            {
                Reg[30 + SenorAddr] = read03RegReturn;
            }
            PA3_PostThing_Status = PA3_CheckSenor160;
            vTaskDelay(20);
        }
        break;
    }
    case PA3_Move_TransportUnit: //修改状态为移动运输单元：运动垂直单元到指定位置，运动水平单元到指定位置
    {
        bool sendSMD57Flag = false;
        static uint8_t MTU_RetryTimes = 0;                                   //重试次数
        PA3_SMD_H.TargetLoction = StepMotorLoc[Reg[SLAVER_MISSION_NUM] - 1]; //更改垂直电机的目标位置为预设位置
        sendSMD57Flag = VTaskNoteMdMaster(MD_SEND, 25, 0x20, 0x001e);
        sendSMD57Flag = VTaskNoteMdMaster(MD_SEND, 25, 0x21, 0x0064);
        sendSMD57Flag = VTaskNoteMdMaster(MD_SEND, 25, 0x22, 0x0064);
        sendSMD57Flag = VTaskNoteMdMaster(MD_SEND, 25, 0x23, 0x01f4);
        if (Reg[SLAVER_MISSION_NUM] <= PA3_NUMBER_LIMIT / 2) //如果是外侧的
        {
            sendSMD57Flag = VTaskNoteMdMaster(MD_SEND, 25, 0x24, 0xffff);
            sendSMD57Flag = VTaskNoteMdMaster(MD_SEND, 25, 0x25, 0xf63c); //运动水平单元
        }
        else
        {
            sendSMD57Flag = VTaskNoteMdMaster(MD_SEND, 25, 0x24, 0);
            sendSMD57Flag = VTaskNoteMdMaster(MD_SEND, 25, 0x25, 0); //运动水平单元
        }
        sendSMD57Flag = VTaskNoteMdMaster(MD_SEND, 25, 0x27, 0x0005); //开启水平单元运动
        if (sendSMD57Flag == false)                                   //发送的几个命令有一个失败，那么水平的那元运行一定是失败的
        {
            if (MTU_RetryTimes >= 3)
            {
                MTU_RetryTimes = 0;
                PA3_PostThing_Status = PA3_Post_Err; //超过重试限制，就转为错误态
                break;
            }
            MTU_RetryTimes++;
            PA3_PostThing_Status = PA3_Move_TransportUnit; //更改状态为”移动运输单元“，继续执行当前状态
        }
        else
        {
            MTU_RetryTimes = 0;
            PA3_PostThing_Status = PA3_Wait_TransportUnit_H; //更改状态为等待水平单元到位态
        }

        break;
    }
    case PA3_Wait_TransportUnit_H: //等待水平单元到位，为层板运动做准备，层板运动的必要条件就是水平单元到位
    {
        static uint16_t PWT_RetryTimes = 0;
        if (true == VTaskNoteMdMaster(MD_READ, 25, 0x0007, 0)) //读取57电机状态，看是否已经到位
        {
            if ((read03RegReturn & 0x0001) != 0x0001) //说明是57没有到位
            {
                if (PWT_RetryTimes >= 600) //超过六秒没有到位，就认为发生了某种错误
                {
                    PWT_RetryTimes = 0;
                    PA3_PostThing_Status = PA3_Post_Err; //超过重试限制，就转为错误态
                    break;
                }
                PWT_RetryTimes++;
                PA3_PostThing_Status = PA3_Wait_TransportUnit_H; //保持当前状态，继续读取57状态
                vTaskDelay(10);                                  //务必交出线程运行权
            }
            else //已经读取到到位信号
            {
                PWT_RetryTimes = 0;
                PA3_PostThing_Status = PA3_Wait_TransportUnit_V; //变更状态为等待竖直单元到位
                break;
            }
        }
        break;
    }
    case PA3_Wait_TransportUnit_V: //等待垂直运动单元，垂直运动单元需要到一定范围，才会掉衣服，不是必要条件
    {
        if (PA3_SMD_H.AbsLotion <= PA3_SMD_H.TargetLoction) //如果目标位置在当前位置的上面，那么我们无需等待完全到位
        {
            if (PA3_SMD_H.TargetLoction - PA3_SMD_H.AbsLotion <= 5500) //约还有30cm左右距离就可以开启掉落了
            {
                PA3_PostThing_Status = PA3_Move_TrackUnit; //更改状态为转动履带；
                break;
            }
        }
        else //如果目标位置在下面，那么必须等待完全到位
        {
            PA3_PostThing_Status = PA3_Wait_TransportUnit_V; //保持当前状态直到PA3_SMD_H.AbsLotion = PA3_SMD_H.TargetLoction
            vTaskDelay(10);                                  //务必交出线程运行权
        }
        break;
    }
    case PA3_Move_TrackUnit: //移动层板
    {
        static uint8_t PMT_Retrytimes = 0;
        bool moveTrackFlag = false;

        moveTrackFlag = VTaskNoteMdMaster(MD_SEND, Reg[SLAVER_MISSION_NUM], 0x02, 0x02); //让对应层板履带转动
        if (moveTrackFlag == false)
        {
            if (PMT_Retrytimes++ >= 3)
            {
                PMT_Retrytimes = 0;
                PA3_PostThing_Status = PA3_Post_Err; //超过重试限制，就转为错误态
                break;
            }
            PMT_Retrytimes++;
            PA3_PostThing_Status = PA3_Move_TrackUnit; //如果命令发送不成功，保持当前状态重试
            vTaskDelay(10);                            //务必交出线程运行权
        }
        else
        {
            PMT_Retrytimes = 0;
            PA3_PostThing_Status = PA3_Wait_ContraLaser_Active; //更改状态为：等待对应激光被压住
        }
        break;
    }
    case PA3_Wait_ContraLaser_Active: //等待对应激光被压住
    {
        BaseType_t PWCA_err = pdFALSE; //

        if (Reg[SLAVER_MISSION_NUM] <= PA3_NUMBER_LIMIT / 2) //如果是外侧的
        {
            //内外两侧的激光都是一主一备，我们在这检测哪个激光有效，只开启有效的激光中断线
            if (PBin(1) == 1)
            {
                Enable_Line(1);
            }
            else if (PBin(2) == 1) //如果上一个if成立，那么这边不管成不成立都不会执行
            {
                Enable_Line(2);
            }
        }
        else
        {
            if (PCin(4) == 1)
            {
                Enable_Line(4);
            }
            else if (PAin(6) == 1) //如果上一个if成立，那么这边不管成不成立都不会执行
            {
                Enable_Line(6);
            }
        }
        PWCA_err = xSemaphoreTake(BinarySem_Laser, 4000); //等待激光中断发送的信号量，这边务必进行超时处理
        if (PWCA_err == pdFALSE)                          //超时了
        {
            VTaskNoteMdMaster(MD_SEND, Reg[SLAVER_MISSION_NUM], 0x02, 0x03);
            PA3_PostThing_Status = PA3_Post_Err; //超时可能是没有衣服或者激光故障
        }
        else
        {
            PA3_PostThing_Status = PA3_Wait_ContraLaser_Inactive; //正常接受更改状态为等待激光被释放
        }

        break;
    }
    case PA3_Wait_ContraLaser_Inactive:
    {
        BaseType_t PWCI_err = pdFALSE;                       //
        if (Reg[SLAVER_MISSION_NUM] <= PA3_NUMBER_LIMIT / 2) //如果是外侧的
        {
            if (PBin(1) == 0)
            {
                Enable_Line(1);
            }
            else if (PBin(2) == 0)
            {
                Enable_Line(2);
            }
        }
        else
        {
            if (PCin(4) == 0)
            {
                Enable_Line(4);
            }
            else if (PAin(6) == 0)
            {
                Enable_Line(6);
            }
        }
        PWCI_err = xSemaphoreTake(BinarySem_Laser, portMAX_DELAY); //获取信号量//等待信号量
        if (PWCI_err == pdFALSE)
        {
            VTaskNoteMdMaster(MD_SEND, Reg[SLAVER_MISSION_NUM], 0x02, 0x03);
            PA3_PostThing_Status = PA3_Post_Err; //超时可能是没有衣服或者激光故障
        }
        else
        {
            PA3_PostThing_Status = PA3_Stop_TrackUnit; //更改状态为停止层板单元
        }

        break;
    }
    case PA3_Stop_TrackUnit: //层板停止，通过协议发送的指令务必重试
    {
        bool PST_StopFlag = false;
        static uint8_t PST_RetryTimes = 0;
        PST_StopFlag = VTaskNoteMdMaster(MD_SEND, Reg[SLAVER_MISSION_NUM], 0x02, 0x03); //让对应层板履带停止
        if (PST_StopFlag == false)
        {
            if (PST_RetryTimes >= 3)
            {
                PST_RetryTimes = 0;
                PA3_PostThing_Status = PA3_Post_Err;
            }
            PST_RetryTimes++;
            PA3_PostThing_Status = PA3_Stop_TrackUnit; //保持状态重试
            vTaskDelay(10);                            //移交运行权
        }
        else
        {
            PST_RetryTimes = 0;
            PA3_PostThing_Status = PA3_Check_laserInTransport; //更改状态为检查取货篓子里面是否在存在物体
        }
        break;
    }
    case PA3_Check_laserInTransport: //检查是篓子中否存在物体
    {
        static uint16_t PCL_Retrytimes = 0;
        if (PAin(4) == 0) //如果说存在
        {
            PCL_Retrytimes = 0;
            Reg[102] = 1;
            PA3_PostThing_Status = PA3_Move_Transport_Portals; //更改状态为 移动运输单元到取物口
        }
        else
        {
            if (PCL_Retrytimes >= 300) // 3秒之后认为失效
            {
                PCL_Retrytimes = 0;
                PA3_PostThing_Status = PA3_Post_Err;
            }
            PCL_Retrytimes++;
            Reg[102] = 0;
            PA3_PostThing_Status = PA3_Check_laserInTransport; //不在持续读取
            vTaskDelay(10);
        }
        break;
    }
    case PA3_Move_Transport_Portals: // 移动运输单元到取物口
    {
        static uint16_t PMTP_Retrytimes = 0;
        bool sendSMD57Flag1 = false;
        PA3_SMD_H.TargetLoction = StepMotorLoc[20]; //更改垂直电机的目标位置为预设位置
        sendSMD57Flag1 = VTaskNoteMdMaster(MD_SEND, 25, 0x20, 0x001e);
        sendSMD57Flag1 = VTaskNoteMdMaster(MD_SEND, 25, 0x21, 0x0064);
        sendSMD57Flag1 = VTaskNoteMdMaster(MD_SEND, 25, 0x22, 0x0064);
        sendSMD57Flag1 = VTaskNoteMdMaster(MD_SEND, 25, 0x23, 0x01f4);
        sendSMD57Flag1 = VTaskNoteMdMaster(MD_SEND, 25, 0x24, 0xffff);
        sendSMD57Flag1 = VTaskNoteMdMaster(MD_SEND, 25, 0x25, 0xf63c);
        sendSMD57Flag1 = VTaskNoteMdMaster(MD_SEND, 25, 0x27, 0x0005); //移动水平单元到最前端
        if (sendSMD57Flag1 == false)
        {
            if (PMTP_Retrytimes >= 3)
            {
                PMTP_Retrytimes = 0;
                PA3_PostThing_Status = PA3_Post_Err;
            }
            PMTP_Retrytimes++;
            PA3_PostThing_Status = PA3_Move_Transport_Portals; //命令如果发送不成功，保持当前状态重试读取
        }
        else
        {
            PMTP_Retrytimes = 0;
            //	vTaskDelay(300);
            PA3_PostThing_Status = PA3_Wait_HoldDoor; //改变状态为等待水平单元顶门
            read03RegReturn = 0;
        }
        break;
    }
    case PA3_Wait_HoldDoor: //等待水平单元顶门
    {
        static uint8_t PWH_CommondRetrytimes = 0;
        static uint16_t PWH_ResultRetrytimes = 0;

        if (true == VTaskNoteMdMaster(MD_READ, 25, 0x0007, 0)) //命令发送成功
        {
            if ((read03RegReturn & 0x0001) != 0x0001) //说明是57还没有到位
            {
                if (PWH_ResultRetrytimes >= 500)
                {
                    PWH_ResultRetrytimes = 0;
                    PA3_PostThing_Status = PA3_Post_Err;
                    break;
                }
                PWH_ResultRetrytimes++;
                PA3_PostThing_Status = PA3_Wait_HoldDoor; //等待到位
                vTaskDelay(10);
            }
            else
            {
                PWH_CommondRetrytimes = 0;
                PWH_ResultRetrytimes = 0;
                PA3_PostThing_Status = PA3_Wait_H_Portals; //改变状态为等待竖直单元到取物口
                break;
            }
        }
        else //命令发送不成功
        {
            if (PWH_CommondRetrytimes >= 3)
            {
                PWH_CommondRetrytimes = 0;
                PA3_PostThing_Status = PA3_Post_Err;
                break;
            }
            PWH_CommondRetrytimes++;
            PA3_PostThing_Status = PA3_Wait_HoldDoor; //等待到位
        }
        break;
    }
    case PA3_Wait_H_Portals: //等待竖直单元到取物口，此状态下一个状态是控制闸门降下
    {
        if (PA3_SMD_H.AbsLotion <= PA3_SMD_H.TargetLoction) //如果说目标位置在当前位置的上面，也就是说取物口在运动上方
        {
            if (PA3_SMD_H.TargetLoction - PA3_SMD_H.AbsLotion <= 5000)
            {
                PA3_PostThing_Status = PA3_Down_Gate; //改变状态为  通知降下闸门
            }
            else
            {
                PA3_PostThing_Status = PA3_Wait_H_Portals;
                vTaskDelay(10); //移交运行权
            }
        }
        else //
        {
            if (PA3_SMD_H.AbsLotion - PA3_SMD_H.TargetLoction <= 5000)
            {
                PA3_PostThing_Status = PA3_Down_Gate; //改变状态为  通知降下闸门
            }
            else
            {
                PA3_PostThing_Status = PA3_Wait_H_Portals;
                vTaskDelay(10); //移交运行权
            }
        }

        break;
    }
    case PA3_Down_Gate: //通知降下闸门
    {
        // if (Reg[103] != 1)
        // {
        //     PA3_PostThing_Status = PA3_Down_Gate; //上位机没有读取成功
        //     vTaskDelay(10);                       //移交运行权
        //     break;
        // }
        static uint8_t PDG_Retrytimes = 0;
        if (VTaskNoteMdMaster(MD_SEND, 26, 22, 0) == false) //发送闸门降下命令
        {
            if (PDG_Retrytimes++ >= 3)
            {
                PDG_Retrytimes = 0;
                PA3_PostThing_Status = PA3_Post_Err;
            }
            PA3_PostThing_Status = PA3_Down_Gate; //发送失败保持当前状态重新发送
            vTaskDelay(10);                       //移交运行权
        }
        else
        {
            PDG_Retrytimes = 0;
            PA3_PostThing_Status = PA3_Wait_Gate_Down; //改变状态为等待闸门降落好
        }
        break;
    }
    case PA3_Wait_Gate_Down: //等待闸门完全降落好
    {
        static uint8_t PWGD_CommendRetrytimes = 0;
        static uint16_t PWGD_ResultRetrytimes = 0;
        if (true == VTaskNoteMdMaster(MD_READ, 26, 30, 0)) //查询闸门零点开关状态//命令发送成功
        {
            if ((read03RegReturn) == 1) //如果零点被压住了
            {
                PWGD_ResultRetrytimes = 0;
                PWGD_CommendRetrytimes = 0;
                PA3_PostThing_Status = PA3_Reach_Transport; //更改状态为伸出取货娄
            }
            else
            {
                if (PWGD_ResultRetrytimes++ > 1000)
                {
                    PWGD_ResultRetrytimes = 0;
                    PA3_PostThing_Status = PA3_Post_Err;
                    break;
                }
                PA3_PostThing_Status = PA3_Wait_Gate_Down; //等待闸门
                vTaskDelay(10);                            //移交运行权
                break;
            }
        }
        else //命令发送失败
        {
            if (PWGD_CommendRetrytimes++ >= 3)
            {
                PWGD_CommendRetrytimes = 0;
                PA3_PostThing_Status = PA3_Post_Err;
							                    break;

            }
            PA3_PostThing_Status = PA3_Wait_Gate_Down; //等待闸门
						vTaskDelay(10);                            //移交运行权
        }
        break;
    }

    case PA3_Reach_Transport: //伸出取物口
    {
        static uint8_t PRT_RetryTimes = 0;
        bool sendSMD57Flag2 = false;
        sendSMD57Flag2 = VTaskNoteMdMaster(MD_SEND, 25, 0x20, 0x001e);
        sendSMD57Flag2 = VTaskNoteMdMaster(MD_SEND, 25, 0x21, 0x0064);
        sendSMD57Flag2 = VTaskNoteMdMaster(MD_SEND, 25, 0x22, 0x0064);
        sendSMD57Flag2 = VTaskNoteMdMaster(MD_SEND, 25, 0x23, 0x01f4);
        sendSMD57Flag2 = VTaskNoteMdMaster(MD_SEND, 25, 0x24, 0xffff);
        sendSMD57Flag2 = VTaskNoteMdMaster(MD_SEND, 25, 0x25, 0xe69c);
        sendSMD57Flag2 = VTaskNoteMdMaster(MD_SEND, 25, 0x27, 0x0005);
        if (sendSMD57Flag2 == false)
        {
            if (PRT_RetryTimes++ >= 3)
            {
                PRT_RetryTimes = 0;
                PA3_PostThing_Status = PA3_Post_Err;
                break;
            }
            PA3_PostThing_Status = PA3_Reach_Transport; //保持状态，重试
            vTaskDelay(10);                             //移交运行权
        }
        else
        {
            PRT_RetryTimes = 0;
            PA3_PostThing_Status = PA3_Wait_Things_null; //等待取物口物品被取出
        }
        break;
    }
    case PA3_Wait_Things_null: //等待被取出
    {
        if (PAin(4) == 0)
        {
            PA3_PostThing_Status = PA3_Wait_Things_null; //保持读取
            vTaskDelay(10);
        }
        else
        {
            PA3_PostThing_Status = PA3_Back_TransportUnit; //收回取物娄
        }
        break;
    }
    case PA3_Back_TransportUnit: //收回取物娄
    {
        bool sendSMD57Flag3 = false;
        vTaskDelay(1000);
        PA3_SMD_H.TargetLoction = StepMotorLoc[20]; //更改垂直电机的目标位置为预设位置
        sendSMD57Flag3 = VTaskNoteMdMaster(MD_SEND, 25, 0x20, 0x001e);
        sendSMD57Flag3 = VTaskNoteMdMaster(MD_SEND, 25, 0x21, 0x0064);
        sendSMD57Flag3 = VTaskNoteMdMaster(MD_SEND, 25, 0x22, 0x0064);
        sendSMD57Flag3 = VTaskNoteMdMaster(MD_SEND, 25, 0x23, 0x01f4);
        sendSMD57Flag3 = VTaskNoteMdMaster(MD_SEND, 25, 0x24, 0xffff);
        sendSMD57Flag3 = VTaskNoteMdMaster(MD_SEND, 25, 0x25, 0xF63c);
        sendSMD57Flag3 = VTaskNoteMdMaster(MD_SEND, 25, 0x27, 0x0005);
        if (sendSMD57Flag3 == false)
        {
            PA3_PostThing_Status = PA3_Back_TransportUnit; //更改状态为收回取物娄，重试
            vTaskDelay(10);                                //移交运行权
        }
        else
        {
            PA3_PostThing_Status = PA3_Close_Gate; //关闭门
        }
        break;
    }
    case PA3_Close_Gate: //关闭门
    {
        vTaskDelay(300);
        if (VTaskNoteMdMaster(MD_SEND, 26, 22, 7300) == false) //
        {
            PA3_PostThing_Status = PA3_Close_Gate;
            vTaskDelay(10); //移交运行权
        }
        else
        {
            PA3_PostThing_Status = PA3_Check_Gate_CloseComplete;
        }
        break;
    }
    /**************************************************lll*/
    case PA3_Check_Gate_CloseComplete: //检查闸门顶点位置是否到位/**********************/
    {
        static uint8_t PCGC_CommendRetrytimes = 0;
        static uint16_t PCGC_ResultRetrytimes = 0;
        if (true == VTaskNoteMdMaster(MD_READ, 26, 31, 0)) //查询闸门顶点开关状态//命令发送成功
        {
            if ((read03RegReturn) == 1) //如果顶点被压住了
            {
                PCGC_ResultRetrytimes = 0;
                PCGC_CommendRetrytimes = 0;
                PA3_PostThing_Status = PA3_Post_Done; //更改状态为伸出取货娄
            }
            else
            {
                if (PCGC_ResultRetrytimes++ > 1000)
                {
                    PCGC_ResultRetrytimes = 0;
                    PA3_PostThing_Status = PA3_Post_Err;
                    break;
                }
                PA3_PostThing_Status = PA3_Check_Gate_CloseComplete; //等待闸门
                vTaskDelay(10);                                      //移交运行权
                break;
            }
        }
        else //命令发送失败
        {
            if (PCGC_CommendRetrytimes++ >= 3)
            {
                PCGC_CommendRetrytimes = 0;
                PA3_PostThing_Status = PA3_Post_Err;
            }
            PA3_PostThing_Status = PA3_Check_Gate_CloseComplete; //等待闸门
        }
        break;
    }
    case PA3_Post_Done:
    {
        Reg[SLAVER_MISSION_NUM] = 0;
        Reg[102] = 0;
        Reg[103] = 0;

        PA3_PostThing_Status = PA3_Command_Receive;
        break;
    }
    case PA3_Post_Err:
    {
        Reg[SLAVER_MISSION_NUM] = 0;
        Reg[102] = 0;
        Reg[103] = 0;

        static bool ErrFlag = false;
        if (ErrFlag == false)
        {
            Reg[0] = 0xffff; //挂错误码
            ErrFlag = true;
        }

        if (Reg[0] == 0xffff) //错误码一直存在
        {
            PA3_PostThing_Status = PA3_Post_Err;
            vTaskDelay(10); //移交运行权
        }
        else if (Reg[0] == 0)
        {
            PA3_PostThing_Status = PA3_Command_Receive;
            ErrFlag = false;
        }
        vTaskDelay(10); //移交运行权
        break;
    }
    default:
        break;
    }
}