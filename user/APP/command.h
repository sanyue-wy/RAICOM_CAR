//
// Created by wy on 2026/4/7.
//

#ifndef command_H
#define command_H

#include "remote.h"
#include "Chassis.h"
#include "test.h"

// 命令状态结构
typedef struct {
    RemoteStatus_t remote_status;
    uint8_t system_ready;
    uint8_t error_code;
} CommandStatus_t;

// 函数声明
void Command_Init(void);
void Command_Process(void);
CommandStatus_t Command_GetStatus(void);

#endif //command_H