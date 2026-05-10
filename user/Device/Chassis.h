//
// Created by wy on 2026/4/6.
//

#ifndef Chassis_H
#define Chassis_H

#include "encoder_motor.h"
#include "FastMathFunctions.h"

#define SOME_SIDE_WHEEL_DISTANCE_HALF 0.12f
#define FRONT_LEFT_WHEEL_DISTANCE_HALF 0.085f
#define WHEEL_DIAMETER  0.08f
#define WHEEL_REVISE_FATOR 1.0f

void chassis_turn(float angle);
void chassis_location(float x, float y);
void chassis_init(void);
void chassis_setspeed(float vx, float vy);











#endif //Chassis_H