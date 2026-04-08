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
*正反向为Y轴，右方向为X轴，m/s
 * 顺时针为正， rad/s
 ***/
void chassis_setspeed(float vx, float vy, float vw)
{
    float vp = vw * ( SOME_SIDE_WHEEL_DISTANCE + FRONT_LEFT_WHEEL_DISTANCE);
    float v1 = vx - vy - vp;
    float v2 = vx + vy + vp;
    float v3 = vx - vy + vp;
    float v4 = vx + vy - vp;
    //将运动学解算得到的线速度转换为转速
    v1 = linear_speed_to_rps(v1);
    v4 = linear_speed_to_rps(v4);
    v2 = linear_speed_to_rps(v2);
    v3 = linear_speed_to_rps(v3);

    //设置实际速度
     encoder_motor_set_speed(&motor1, v1);
    encoder_motor_set_speed(&motor2, v2);
    encoder_motor_set_speed(&motor3, v3);
    encoder_motor_set_speed(&motor4, v4);

}
