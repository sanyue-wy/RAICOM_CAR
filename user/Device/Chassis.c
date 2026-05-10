//
// Created by wy on 2026/4/6.
//

#include "Chassis.h"

//将线速度映射到轮子转速上
static inline float linear_speed_to_rps( float speed)
{
    return speed / (PI *WHEEL_DIAMETER) *WHEEL_REVISE_FATOR;
}


void motor_init(void);
extern EncoderMotorObjectTypeDef motor1; /* 电机对象实例 */
extern EncoderMotorObjectTypeDef motor2; /* 电机对象实例 */
extern EncoderMotorObjectTypeDef motor3; /* 电机对象实例 */
extern EncoderMotorObjectTypeDef motor4; /* 电机对象实例 */
/***
 *
 * @brief 底盘初始化
 */
void chassis_init(void)
{

    motor_init();
}

/***
 *
 *@brief 底盘速度控制
 *motor1,motor2,motor3,motor4分别为前左，前右，后左，后右轮子
*正方向为x轴，左方向为y轴，每个轮子转速，最大为1.5rps

 ***/
void chassis_setspeed(float vx, float vy)
{

    float v1 = vx-vy;
    float v2 = -vx-vy;
    float v3 = vx+vy;
    float v4 = -vx+vy;


    //设置实际速度
    encoder_motor_set_speed(&motor1, v1);
    encoder_motor_set_speed(&motor2, v2);
    encoder_motor_set_speed(&motor3, v3);
    encoder_motor_set_speed(&motor4, v4);

}


/**
 *
 * @brief 底盘位置控制
 */
void chassis_location(float x, float y)
{
    float num1=0;
    float num2=0;
    float num3=0;
    float num4=0;

    num1=x-y;
    num2=-x-y;
    num3=x+y;
        num4=-x+y;

    encoder_moter_set_position(&motor1,num1);
    encoder_moter_set_position(&motor2, num2);
    encoder_moter_set_position(&motor3, num3);
    encoder_moter_set_position(&motor4, num4);
}
/**
 * @brief 底盘位转弯
 * @param
 *
 */
void chassis_turn(float angle)
{
     float v1 = -angle;
     float v2 = -angle;
     float v3 = -angle;
     float v4 = -angle;

    //设置实际速度
       encoder_motor_set_speed(&motor1, v1);
       encoder_motor_set_speed(&motor2, v2);
       encoder_motor_set_speed(&motor3, v3);
       encoder_motor_set_speed(&motor4, v4);

}