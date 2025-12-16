//#ifndef __SMC_H
//#define __SMC_H
//#include "main.h"
//#include "M3508.h"
//
//extern  int16_t current_speed;
//extern  int16_t current_angle;
//extern  int16_t current_A;
//extern float m;
//extern float n;
//extern float a;
//
//typedef struct
//{
//    float C;  //滑模面参数，决定误差收敛参数
//    float K;  //切换控制增益系数，决定系统响应速度
//    float target;  //目标角度
//    float output_limit;  //输出限幅
//    float boundary_layer;  //边界层厚度
//
//}SMC_Params;
//
//void SMC_Init(SMC_Params *params,float C,float K,float boundary_layer,float output_limit);
//float SMC_Control_Calculate(SMC_Params *params,float currentangle,float currentspeed);
//float SMC_Control_Loop(SMC_Params *params);
//#endif







#ifndef SMC_H
#define SMC_H

#include "main.h" // 确保包含必要的硬件驱动头文件

extern float c;
extern  float d;
extern  float e;

// 滑模控制器主参数结构体
typedef struct {
    float C;              // 滑模面系数
    float K;              // 切换控制增益
    float target;         // 目标角度
    float output_limit;   // 输出限幅
    float boundary_layer; // 边界层厚度
} SMC_Params;

// 增益调度目标参数结构体
typedef struct {
    float K;              // 目标切换增益
    float boundary_layer; // 目标边界层
} SMC_Gains;

// 外部变量声明（根据您的实际项目调整）
extern int16_t current_angle;
extern int16_t current_speed;
extern int16_t current_A;
extern void Send_motor(int16_t current);

// 函数声明
void SMC_Init(SMC_Params *params, float C, float K, float boundary_layer, float output_limit);
float SMC_Control_Calculate(SMC_Params *params, float currentangle, float currentspeed);
float SMC_Control_Loop(SMC_Params *params);
void Angle_OverZero_Handle(float target_angle, float current_angle_x);
// === 新增的核心函数 ===
void gains_smc_schedule(SMC_Params *motor_smc, int16_t real_current);

#endif














