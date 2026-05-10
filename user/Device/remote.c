//
// Created by wy on 2026/4/7.
//

#include "remote.h"

// 全局变量
static uint8_t uart3_rx_buf[REMOTE_PACKET_SIZE];
static RemoteStatus_t remote_status = {
    .direction = DIR_STOP,
    .speed = 0,
    .packet_valid = 0
};

// UART3接收回调函数
static void Remote_UART3_Callback(uint8_t *pData, uint16_t size)
{
    if (size == REMOTE_PACKET_SIZE) {
        // 检查数据包格式
        if (pData[0] == REMOTE_PACKET_HEADER && pData[3] == REMOTE_PACKET_TAIL) {
            // 更新状态
            remote_status.direction = (RemoteDirection_t)pData[1];
            remote_status.speed = pData[2];
            remote_status.packet_valid = 1;
            Sendarry(pData,4);
        } else {
            remote_status.packet_valid = 0;
        }
    } else {
        remote_status.packet_valid = 0;
    }
}

// 初始化上位机接受
void Remote_Init(void)
{
    // 初始化UART3接收
    AttachInterrupt_UART_DMA(&huart3, uart3_rx_buf, REMOTE_PACKET_SIZE, Remote_UART3_Callback);
}

//uart1用来发送

//初始化下位机接受


// 处理数据
void Remote_Process(void)
{
    // 这里可以添加额外的处理逻辑
    // 例如超时检测、数据验证等
}

// 获取状态
RemoteStatus_t Remote_GetStatus(void)
{
    return remote_status;
}


void Sendarry(uint8_t *array, uint16_t length)
{
    HAL_UART_Transmit(&huart3, array, length, HAL_MAX_DELAY);
}
