/**
 * @file motor_porting.c
 * @author Lu Yongping (Lucas@hiwonder.com)
 * @brief 编码器电机测速示例，马达硬件接口适配
 * @version 0.1
 * @date 2023-07-12
 *
 * @copyright Copyright (c) 2023
 *
 */


#include "tim.h"
#include "encoder_motor.h"
#include "drv_tim.h"

/* 全局变量 */
EncoderMotorObjectTypeDef motor1; /* 电机对象实例 */
EncoderMotorObjectTypeDef motor2; /* 电机对象实例 */
EncoderMotorObjectTypeDef motor3; /* 电机对象实例 */
EncoderMotorObjectTypeDef motor4; /* 电机对象实例 */

/* USER CODE BEGIN 4 */
/**
  * @brief 定时器7的中断处理函数
  * @retval None.
  */
void TIM7_DAC_IRQHandler(void)
{

	encoder_update(&motor1, 0.01, __HAL_TIM_GET_COUNTER(&htim5)); /* 更新计算电机速度 */
	encoder_motor_control(&motor1, 0.01);  /* 更新 PID 速度控制 */

	encoder_update(&motor2, 0.01, __HAL_TIM_GET_COUNTER(&htim2)); /* 更新计算电机速度 */
	encoder_motor_control(&motor2, 0.01);  /* 更新 PID 速度控制 */

	encoder_update(&motor3, 0.01, __HAL_TIM_GET_COUNTER(&htim4)); /* 更新计算电机速度 */
	encoder_motor_control(&motor3, 0.01);  /* 更新 PID 速度控制 */

	encoder_update(&motor4, 0.01, __HAL_TIM_GET_COUNTER(&htim3)); /* 更新计算电机速度 */
	encoder_motor_control(&motor4, 0.01);  /* 更新 PID 速度控制 */

// 	encoder_motor_calc_update(&motor1, 0.01, __HAL_TIM_GET_COUNTER(&htim5)); /* 更新计算电机位置并进行位置控制 */
// encoder_motor_calc_update(&motor2, 0.01, __HAL_TIM_GET_COUNTER(&htim2)); /* 更新计算电机位置并进行位置控制 */
// encoder_motor_calc_update(&motor3, 0.01, __HAL_TIM_GET_COUNTER(&htim4)); /* 更新计算电机位置并进行位置控制 */
// encoder_motor_calc_update(&motor4, 0.01, __HAL_TIM_GET_COUNTER(&htim3)); /* 更新计算电机位置并进行位置控制 */
}


/**
  * @brief 定时器5中断处理函数
  * @retval None.
  */
void Motor1_callback(void)
{

		if(__HAL_TIM_IS_TIM_COUNTING_DOWN(&htim5)) {   /* 检测到编码器为减计数 */
			--motor1.overflow_num; /* 将溢出计数减一 */
		} else {
			++motor1.overflow_num; /* 将溢出计数加一 */
		}


}

/**
  * @brief 定时器2中断处理函数
  * @retval None.
  */
void Motor2_callback(void)
{

	if(__HAL_TIM_IS_TIM_COUNTING_DOWN(&htim2)) {   /* 检测到编码器为减计数 */
		--motor2.overflow_num; /* 将溢出计数减一 */
	} else {
		++motor2.overflow_num; /* 将溢出计数加一 */
	}


}

/**
  * @brief 定时器4中断处理函数
  * @retval None.
  */
void Motor3_callback(void)
{

	if(__HAL_TIM_IS_TIM_COUNTING_DOWN(&htim4)) {   /* 检测到编码器为减计数 */
		--motor3.overflow_num; /* 将溢出计数减一 */
	} else {
		++motor3.overflow_num; /* 将溢出计数加一 */
	}


}

/**
  * @brief 定时器3中断处理函数
  * @retval None.
  */
void Motor4_callback(void)
{

	if(__HAL_TIM_IS_TIM_COUNTING_DOWN(&htim3)) {   /* 检测到编码器为减计数 */
		--motor4.overflow_num; /* 将溢出计数减一 */
	} else {
		++motor4.overflow_num; /* 将溢出计数加一 */
	}


}






/**
 * @brief 设置电机速度  -1000 ~ 1000
 * @param self 编码器电机对象
 * @param pulse 新的PWM值, -1000~1000, 对应正反转0~100%转速
 * @retval None.
*/
void motor1_set_pulse(EncoderMotorObjectTypeDef *self, int pulse)
{
    if(pulse > 0) {  /* 正转 */
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, pulse);
    } else if(pulse < 0) {  /* 反转 */
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 0);
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, -pulse);
    } else {  /* 停止 */
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);
        __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 0);
    }
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);
}

void motor2_set_pulse(EncoderMotorObjectTypeDef *self, int speed)
{
	if(speed > 0) {
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0);
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, speed);
	} else if(speed < 0) {
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 0);
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, -speed);
	} else {
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 0);
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, 0);
	}
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
}

void  motor3_set_pulse(EncoderMotorObjectTypeDef *self, int speed)
{
	HAL_TIM_PWM_Stop(&htim9, TIM_CHANNEL_1);
	HAL_TIM_PWM_Stop(&htim9, TIM_CHANNEL_2);
	if(speed > 0) {
		__HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_2, 0);
		__HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_1, speed);
	} else if(speed <0) {
		__HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_1, 0);
		__HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_2, -speed);
	} else {
		__HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_1, 0);
		__HAL_TIM_SET_COMPARE(&htim9, TIM_CHANNEL_2, 0);
	}
	HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_2);
}

void motor4_set_pulse(EncoderMotorObjectTypeDef *self, int speed)
{
	HAL_TIM_PWM_Stop(&htim10, TIM_CHANNEL_1);
	HAL_TIM_PWM_Stop(&htim11, TIM_CHANNEL_1);
	if(speed > 0) {
		__HAL_TIM_SET_COMPARE(&htim10, TIM_CHANNEL_1, 0);
		__HAL_TIM_SET_COMPARE(&htim11, TIM_CHANNEL_1, speed);
	} else if(speed < 0) {
		__HAL_TIM_SET_COMPARE(&htim11, TIM_CHANNEL_1, 0);
		__HAL_TIM_SET_COMPARE(&htim10, TIM_CHANNEL_1, -speed);
	} else {
		__HAL_TIM_SET_COMPARE(&htim10, TIM_CHANNEL_1, 0);
		__HAL_TIM_SET_COMPARE(&htim11, TIM_CHANNEL_1, 0);
	}
	HAL_TIM_PWM_Start(&htim10, TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim11, TIM_CHANNEL_1);
}











/**
 * @brief 电机初始化
 * @detials 初始化电机相关内存及定时器
 * @retval None.
 *
 */
void motor_init(void)
{
	TIM_Init(&htim5, Motor1_callback); /* 设置定时器5的回调函数, 用于编码器计数溢出计算 */
	TIM_Init(&htim2, Motor2_callback);
	TIM_Init(&htim4, Motor3_callback);
	TIM_Init(&htim3, Motor4_callback);

	TIM_Init(&htim7,TIM7_DAC_IRQHandler);

    encoder_motor_object_init(&motor1); /* 初始化结构体 */
	encoder_motor_object_init(&motor2); /* 初始化结构体 */
	encoder_motor_object_init(&motor3); /* 初始化结构体 */
	encoder_motor_object_init(&motor4); /* 初始化结构体 */




	motor1.ticks_overflow = 60000;
	motor1.set_pulse = motor1_set_pulse;
	motor1.rps_limit = MOTOR_JGB520_RPS_LIMIT;
    motor1.ticks_per_circle = MOTOR_JGB520_TICKS_PER_CIRCLE; /* 设置电机每转产生的脉冲总数， 用于计算转速转换为转每秒*/
	motor1.pid_controller.set_point=0.0f;
	motor1.pid_controller.kp = MOTOR_JGB520_PID_KP;
	motor1.pid_controller.ki = MOTOR_JGB520_PID_KI;
	motor1.pid_controller.kd = MOTOR_JGB520_PID_KD;
	motor1.position_pid_controller.set_point=0.0f;
	motor1.position_pid_controller.kp = MOTOR_JGB520_PID_POS_KP;
	motor1.position_pid_controller.ki = MOTOR_JGB520_PID_POS_KI;
	motor1.position_pid_controller.kd = MOTOR_JGB520_PID_POS_KD;


	motor2.ticks_overflow = 60000;
	motor2.set_pulse = motor2_set_pulse;
	motor2.rps_limit = MOTOR_JGB520_RPS_LIMIT;
	motor2.ticks_per_circle = MOTOR_JGB520_TICKS_PER_CIRCLE; /* 设置电机每转产生的脉冲总数， 用于计算转速转换为转每秒*/
	motor2.pid_controller.set_point=0.0f;
	motor2.pid_controller.kp = MOTOR_JGB520_PID_KP;
	motor2.pid_controller.ki = MOTOR_JGB520_PID_KI;
	motor2.pid_controller.kd = MOTOR_JGB520_PID_KD;
	motor2.position_pid_controller.set_point=0.0f;
	motor2.position_pid_controller.kp = MOTOR_JGB520_PID_POS_KP;
	motor2.position_pid_controller.ki = MOTOR_JGB520_PID_POS_KI;
	motor2.position_pid_controller.kd = MOTOR_JGB520_PID_POS_KD;


	motor3.ticks_overflow = 60000;
	motor3.set_pulse = motor3_set_pulse;
	motor3.rps_limit = MOTOR_JGB520_RPS_LIMIT;
	motor3.ticks_per_circle = MOTOR_JGB520_TICKS_PER_CIRCLE; /* 设置电机每转产生的脉冲总数， 用于计算转速转换为转每秒*/
	motor3.pid_controller.set_point=0.0f;
	motor3.pid_controller.kp = MOTOR_JGB520_PID_KP;
	motor3.pid_controller.ki = MOTOR_JGB520_PID_KI;
	motor3.pid_controller.kd = MOTOR_JGB520_PID_KD;
	motor3.position_pid_controller.set_point=0.0f;
	motor3.position_pid_controller.kp = MOTOR_JGB520_PID_POS_KP;
	motor3.position_pid_controller.ki = MOTOR_JGB520_PID_POS_KI;
	motor3.position_pid_controller.kd = MOTOR_JGB520_PID_POS_KD;

	motor4.ticks_overflow = 60000;
	motor4.set_pulse = motor4_set_pulse;
	motor4.rps_limit = MOTOR_JGB520_RPS_LIMIT;
	motor4.ticks_per_circle = MOTOR_JGB520_TICKS_PER_CIRCLE; /* 设置电机每转产生的脉冲总数， 用于计算转速转换为转每秒*/
	motor4.pid_controller.set_point=0.0f;
	motor4.pid_controller.kp = MOTOR_JGB520_PID_KP;
	motor4.pid_controller.ki = MOTOR_JGB520_PID_KI;
	motor4.pid_controller.kd = MOTOR_JGB520_PID_KD;
	motor4.position_pid_controller.set_point=0.0f;
	motor4.position_pid_controller.kp = MOTOR_JGB520_PID_POS_KP;
	motor4.position_pid_controller.ki = MOTOR_JGB520_PID_POS_KI;
	motor4.position_pid_controller.kd = MOTOR_JGB520_PID_POS_KD;




	
    /* 电机控制 */
    __HAL_TIM_SET_COUNTER(&htim1, 0); /* 清除定时器计数 */
    __HAL_TIM_ENABLE(&htim1);         /* 启动PWM信号生成定时器 */
    __HAL_TIM_MOE_ENABLE(&htim1);     /* 开启PWM信号输出 */

    /* 编码器 */
    __HAL_TIM_SET_COUNTER(&htim5, 0);               /* 清除定时器计数 */
    __HAL_TIM_CLEAR_IT(&htim5, TIM_IT_UPDATE);      /* 清除更新中断标志 */
    __HAL_TIM_SET_AUTORELOAD(&htim5, motor1.ticks_overflow); /* 设置计数溢出值， 可以通过cubemx设置 */
    __HAL_TIM_ENABLE_IT(&htim5, TIM_IT_UPDATE);     /* 开启更新中断， 用于计数溢出计算 */
    __HAL_TIM_ENABLE(&htim5);                       /* 启动定时器 */
    HAL_TIM_Encoder_Start(&htim5, TIM_CHANNEL_ALL); /* 启动定时器编码器模式 */

	/* 马达 2 */

	__HAL_TIM_SET_COUNTER(&htim1, 0);
	__HAL_TIM_ENABLE(&htim1);
	__HAL_TIM_MOE_ENABLE(&htim1);

	/* 编码器 */
	__HAL_TIM_SET_COUNTER(&htim2, 0);
	__HAL_TIM_CLEAR_IT(&htim2, TIM_IT_UPDATE);
	__HAL_TIM_SET_AUTORELOAD(&htim2, motor2.ticks_overflow); /* 设置计数溢出值， 可以通过cubemx设置 */
	__HAL_TIM_ENABLE_IT(&htim2, TIM_IT_UPDATE);
	__HAL_TIM_ENABLE(&htim2);
	HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);

	/* 马达 3 */

	__HAL_TIM_SET_COUNTER(&htim9, 0);
	__HAL_TIM_ENABLE(&htim9);
	__HAL_TIM_MOE_ENABLE(&htim9);

	/* 编码器 */
	__HAL_TIM_SET_COUNTER(&htim4, 0);
	__HAL_TIM_CLEAR_IT(&htim4, TIM_IT_UPDATE);
	__HAL_TIM_SET_AUTORELOAD(&htim4, motor3.ticks_overflow); /* 设置计数溢出值， 可以通过cubemx设置 */
	__HAL_TIM_ENABLE_IT(&htim4, TIM_IT_UPDATE);
	__HAL_TIM_ENABLE(&htim4);
	HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);

	/* 马达 4 */

	__HAL_TIM_SET_COUNTER(&htim10, 0);
	__HAL_TIM_SET_COUNTER(&htim11, 0);
	__HAL_TIM_ENABLE(&htim10);
	__HAL_TIM_ENABLE(&htim11);
	__HAL_TIM_MOE_ENABLE(&htim10);
	__HAL_TIM_MOE_ENABLE(&htim11);

	/* 编码器 */
	__HAL_TIM_SET_COUNTER(&htim3, 0);
	__HAL_TIM_CLEAR_IT(&htim3, TIM_IT_UPDATE);
	__HAL_TIM_SET_AUTORELOAD(&htim3, motor4.ticks_overflow); /* 设置计数溢出值， 可以通过cubemx设置 */
	__HAL_TIM_ENABLE_IT(&htim3, TIM_IT_UPDATE);
	__HAL_TIM_ENABLE(&htim3);
	HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);







    /* 定时器 */
    /* 需要每10ms计算一次编码器数值来获取速度 */
    __HAL_TIM_SET_PRESCALER(&htim7, 83);        /* TIM6连接到APB1, 时钟为84MHz, 84分频==1MHz */
    __HAL_TIM_SET_AUTORELOAD(&htim7, 10000);    /* 1MHz == 1us/cycle, 10000us == 10ms, 每 10ms产生一次更新中断 */
    __HAL_TIM_SET_COUNTER(&htim7, 0);           /* 清除计数 */
    __HAL_TIM_CLEAR_IT(&htim7, TIM_IT_UPDATE);  /* 清除更新中断 */
    __HAL_TIM_ENABLE_IT(&htim7, TIM_IT_UPDATE); /* 开启更新中断 */
    __HAL_TIM_ENABLE(&htim7);                   /* 启动定时器 */
}









