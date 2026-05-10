//
// Created by wy on 2026/4/6.
//

#include "Debug.h"
/* 全局变量 */
 extern  EncoderMotorObjectTypeDef motor1; /* 电机对象实例 */
 extern  EncoderMotorObjectTypeDef motor2; /* 电机对象实例 */
 extern  EncoderMotorObjectTypeDef motor3; /* 电机对象实例 */
 extern  EncoderMotorObjectTypeDef motor4; /* 电机对象实例 */


//机械臂指令数据
uint8_t arm_mode1[5]={0x07,0x22,0x05,0x00,0x17};
uint8_t arm_mode2[5]={0x07,0x11,0xf2,0x5a,0x17};

void debug_init(void)
{
 //测试下位机通信
 //Remote_Init();

    /* USER CODE END 2 */
    //LCD测试程序
    // HAL_Delay(168);     //初始化延时函数
    // LCD_Init();	   //液晶屏初始化
    //底盘测试
       chassis_init();
    //PID调参
    //chassis_init();

 // chassis_location(10,0);
   chassis_setspeed(0.8,0);
    AttachInterrupt_UART_DMA(&huart1,DataBuff,200,Vofa_Callback);
//encoder_moter_set_position(&motor1, 10);
    //encoder_motor_set_speed(&motor1,0.8);
    //encoder_motor_set_speed(&motor2,0.8);
    //encoder_motor_set_speed(&motor3,0.8);
    // encoder_motor_set_speed(&motor4,0.8);
}


void debug_run(void)
{
 //Sendarry(arm_mode2,5);
 //HAL_Delay(3000);

 // Serial_SendArray(arm_mode2,5);+
 //  HAL_Delay(1000);

    //
     //绘图程序
    //uart_pid_to_pid_update();
    //justfloat_displayspeeddata(motor1.position_pid_controller.kp,motor1.position_pid_controller.ki,motor1.position_pid_controller.kd,motor1.position_pid_controller.set_point,motor1.circle_num);
    Chassis_sendspeed(motor1.rps,motor2.rps,motor3.rps,motor4.rps,motor1.pid_controller.set_point,motor2.pid_controller.set_point,motor3.pid_controller.set_point,motor4.pid_controller.set_point);
    //justfloat_displayspeeddata(motor2.pid_controller.kp,motor2.pid_controller.ki,motor2.pid_controller.kd,motor2.pid_controller.set_point,motor2.rps);
    //justfloat_displayspeeddata(motor3.pid_controller.kp,motor3.pid_controller.ki,motor3.pid_controller.kd,motor3.pid_controller.set_point,motor3.rps);
     //justfloat_displayspeeddata(motor4.pid_controller.kp,motor4.pid_controller.ki,motor4.pid_controller.kd,motor4.pid_controller.set_point,motor4.rps);

    //LCD测试
    // main_test(); 		//测试主界面
    // Test_Color();  		//简单刷屏填充测试
    // Test_FillRec();		//GUI矩形绘图测试
    // Test_Circle(); 		//GUI画圆测试
    // Test_Triangle();    //GUI三角形绘图测试
    // English_Font_test();//英文字体示例测试
    // Chinese_Font_test();//中文字体示例测试
    // Pic_test();			//图片显示示例测试
    // Rotate_Test();   //旋转显示测试
    // LCD_showSquare(YELLOW);
    // HAL_Delay(1000);
    // LCD_clear();
    // HAL_Delay(1000);
    // LCD_show_FivePointedStar(160,160,80,BLUE);
    // LCD_clear();
    // HAL_Delay(1000);
    // LCD_show_Triangle(160, 240, 80, YELLOW);
    // LCD_clear();
    // HAL_Delay(1000);

 //底盘运动
    // chassis_setspeed(1,0);
    // HAL_Delay(2000);
    // chassis_setspeed(0,0);
    // HAL_Delay(2000);

    // HAL_Delay(2000);
    // chassis_setspeed(0,0);
    // HAL_Delay(2000);
    // chassis_setspeed(0,0);
    // HAL_Delay(2000);
    // chassis_setspeed(0,0);




}