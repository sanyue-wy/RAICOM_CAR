//
// Created by wy on 2026/4/7.
//

#include "command.h"

uint8_t racall_buff[4]={255,255,255,255};//检验下位机是不是成功接受到

// 全局变量
static CommandStatus_t command_status = {
    .system_ready = 0,
    .error_code = 0
};

// 初始化命令系统
void Command_Init(void)
{
    // 初始化底盘
    chassis_init();
    // 初始化接收器
    Remote_Init();
    // 设置系统就绪标志
    command_status.system_ready = 1;
}

// 处理命令
void Command_Process(void)
{
    // 获取状态
    RemoteStatus_t remote_status = Remote_GetStatus();
    command_status.remote_status = remote_status;
    
    // 处理数据
    Remote_Process();
    
    // 如果数据包有效，控制底盘
    if (remote_status.packet_valid) {
        float vx = 0.0f;
        float vy = 0.0f;
        float vw = 0.0f;
        
        // 根据方向和速度计算底盘速度
        switch (remote_status.direction) {
            case DIR_FORWARD:
                vx = remote_status.speed / 100.0f;
                break;
            case DIR_BACKWARD:
                vx = -remote_status.speed / 100.0f;
                break;
            case DIR_LEFT:
                vy = remote_status.speed / 100.0f;
                break;
            case DIR_RIGHT:
                vy = -remote_status.speed / 100.0f;
                break;
            case DIR_STOP:
                vx = 0.0f;
                vy = 0.0f;
                vw = 0.0f;
                break;
            default:
                break;
        }
        
        // 设置底盘速度
        chassis_setspeed(vx, vy, vw);
        Sendarry(racall_buff,4);
        // 清除错误码
        command_status.error_code = 0;
    } else {
        // 数据包无效，设置错误码
        command_status.error_code = 1;
    }
}

// 获取命令状态
CommandStatus_t Command_GetStatus(void)
{
    return command_status;
}