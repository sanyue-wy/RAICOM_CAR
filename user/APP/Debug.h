//
// Created by wy on 2026/4/6.
//

#ifndef Debug_H
#define Debug_H
#include <stdio.h>
#include "encoder_motor.h"
#include "stm32f4xx_hal.h"
#include "Chassis.h"
#include "drv_usart.h"
#include  "dvc_vofa.h"
#include "command.h"
#include "test.h"
#include "lcd.h"

void debug_init(void);
void debug_run(void);

#endif //Debug_H