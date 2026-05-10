/**
 * @file pid.c
 * @author Lu Yongping (Lucas@hiwonder.com)
 * @brief PID实现
 * @version 0.1
 * @date 2023-07-12
 *
 * @copyright Copyright (c) 2023
 *
 */


#include "pid.h"

void pid_controller_update(PID_ControllerTypeDef *self, float actual, float time_delta) {
	float err = self->set_point - actual;	//计算差值

	//判断死区
	if(-DEAD_ZONE<err&&err<=DEAD_ZONE)
	{
		err=0.0f;

	}


	float proportion = err - self->previous_0_err;	//计算比例

	float integral = 0;
	if (err<KI_OUT&&err>-KI_OUT)
	{
		if (self->ki!=0)
		{
			integral = err * time_delta;	//计算积分
			//积分限幅
			if (integral > KI_OUT) integral = KI_OUT;
			else if (integral < -KI_OUT) integral = -KI_OUT;
		}
		else
		{
			integral = 0;	//如果积分系数为0则不计算积分
		}
	}
	else
	{integral=0;}

	float derivative = (err - 2 * self->previous_1_err + self->previous_0_err) / time_delta; //计算微分
	
	self->output = (self->kp * err) + (self->ki * integral) + (self->kd * derivative); //计算校准后的输出
	if (self->output > OUT) self->output = OUT;	//输出限幅
	else if (self->output < -OUT) self->output = -OUT;

	self->previous_1_err = self->previous_0_err;	//更新上上次的差值
	self->previous_0_err = err;	//更新上次的差值
}









void pid_controller_init(PID_ControllerTypeDef *self, float kp, float ki, float kd) {
	self->set_point = 0;
	self->kp = kp;
	self->ki = ki;
	self->kd = kd;
	self->previous_0_err = 0;
	self->previous_1_err = 0;
	self->output = 0;
}

