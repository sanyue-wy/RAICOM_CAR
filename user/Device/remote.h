//
// Created by wy on 2026/4/7.
//

#ifndef remote_H
#define remote_H

#include "drv_usart.h"
#include "usart.h"

#define REMOTE_PACKET_HEADER 0xFF
#define REMOTE_PACKET_TAIL   0xFE
#define REMOTE_PACKET_SIZE   4

// 方向定义(此处同时扩容了LCD命令接受函数)
typedef enum {
    DIR_FORWARD = 0,
    DIR_BACKWARD,
    DIR_LEFT,
    DIR_RIGHT,
    DIR_STOP,
    DIR_TURN_LEFT,
    LCD_MODE1,
    LCD_MODE2,
    LCD_MODE3,
    LCD_MODE4,
    LCD_MODE5,
    TURN_LEFT,
    TURN_RIGHT,

} RemoteDirection_t;

// 命令数据包结构
typedef struct {
    uint8_t header;
    uint8_t direction;
    uint8_t speed;
    uint8_t tail;
} RemotePacket_t;

// 状态
typedef struct {
    RemoteDirection_t direction;
    uint8_t speed;
    uint8_t packet_valid;
} RemoteStatus_t;

// 函数声明
void Remote_Init(void);
void Remote_Process(void);
RemoteStatus_t Remote_GetStatus(void);
void Sendarry(uint8_t *array, uint16_t length);
#endif //remote_H