//
// Created by wy on 2026/4/7.
//

#include "command.h"
#include "sys/stat.h"
#include "lcd.h"

#define max_speed 0.9f

static uint8_t lcd_executed = 0;


// ===================== 【新增】防抖、保持 =====================
static RemoteDirection_t last_dir = DIR_STOP;
static uint8_t last_speed = 0;
static float last_vx = 0, last_vy = 0, last_angle = 0;

static CommandStatus_t command_status = {
    .system_ready = 0,
    .error_code = 0
};

void Command_Init(void)
{
    HAL_Delay(168);
    LCD_Init();
    chassis_init();
    Remote_Init();
    command_status.system_ready = 1;
}

void Command_Process(void)
{
    Remote_Process();
    RemoteStatus_t remote_status = Remote_GetStatus();
    command_status.remote_status = remote_status;

    // LCD 解锁
    if( !((remote_status.direction >= LCD_MODE1 && remote_status.direction <= LCD_MODE5) && remote_status.speed == 253) ){
        lcd_executed = 0;
    }

    float vx = 0.0f;
    float vy = 0.0f;
    float angle = 0.0f;

    // ===================== 核心：有效数据才更新，无效保持上一次 =====================
    if (remote_status.packet_valid)
    {
        last_dir = remote_status.direction;
        last_speed = remote_status.speed;

        switch (last_dir) {
            case DIR_FORWARD:
                vx = (last_speed / 100.0f) * max_speed;
                vy = 0;
                break;
            case DIR_BACKWARD:
                vx = (-last_speed / 100.0f) * max_speed;
                vy = 0;
                break;
            case DIR_LEFT:
                vy = (last_speed / 100.0f) * max_speed;
                vx = 0;
                break;
            case DIR_RIGHT:
                vy = (-last_speed / 100.0f) * max_speed;
                vx = 0;
                break;
            case DIR_STOP:
                vx = 0; vy = 0;
                break;

            case LCD_MODE1:
                if (last_speed == 253 && !lcd_executed) {
                    lcd_executed = 1;
                    LCD_showSquare(BLUE);
                    HAL_Delay(300);
                    LCD_clear();
                }
                break;
            case LCD_MODE2:
                if (last_speed == 253 && !lcd_executed) {
                    lcd_executed = 1;
                    LCD_showSquare(YELLOW);
                    HAL_Delay(300);
                    LCD_clear();
                }
                break;
            case LCD_MODE3:
                if (last_speed == 253 && !lcd_executed) {
                    lcd_executed = 1;
                    LCD_show_FivePointedStar(160,160,80,YELLOW);
                    HAL_Delay(300);
                    LCD_clear();
                }
                break;
            case LCD_MODE4:
                if (last_speed == 253 && !lcd_executed) {
                    lcd_executed = 1;
                    LCD_show_Triangle(160,240,80,YELLOW);
                    HAL_Delay(300);
                    LCD_clear();
                }
                break;
            case LCD_MODE5:
                if (last_speed == 253 && !lcd_executed) {
                    lcd_executed = 1;
                    LCD_whole(GREEN);
                    HAL_Delay(300);
                    LCD_clear();
                }
                break;

            case TURN_LEFT:
                angle = (last_speed / 100.0f) * max_speed;
                break;
            case TURN_RIGHT:
                angle = (-last_speed / 100.0f) * max_speed;
                break;

            default: break;
        }



        command_status.error_code = 0;
    }


    // 永远稳定输出
    if (remote_status.direction>=DIR_FORWARD&&remote_status.direction<=DIR_STOP)
    {


        chassis_setspeed(vx, vy);
    }
    else if (remote_status.direction>=TURN_LEFT&&remote_status.direction<=TURN_RIGHT)
    {
        chassis_turn(angle);
    }
}

CommandStatus_t Command_GetStatus(void)
{
    return command_status;
}