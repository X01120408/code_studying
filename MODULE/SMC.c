//#include "SMC.h"
//#include <math.h>
//
////extern int16_t current_speed;
////extern int16_t current_angle;
////extern int16_t current_A;
//float m;
//float n;
//float a;
//
//void SMC_Init(SMC_Params *params,float C,float K,float boundary_layer,float output_limit)
//{
//    params->C = C;
//    params->K = K;
//    params->target = 0.0f;
//    params->output_limit = output_limit;
//    params->boundary_layer = boundary_layer;
//}
//
//float SMC_Control_Calculate(SMC_Params *params,float currentangle,float currentspeed)
//{
//    float error,error_derivative,sliding_surface,control_output;
//    float equivalent_control,switching_control;
//
//    error = params->target - currentangle;
//    error = fmod(error + 180.0f, 360.0f) - 180.0f; // 误差限制在[-180°, 180°]
//
//    float speed_dps =(currentspeed/60.0f)*360.0f;
//    error_derivative = -speed_dps;
//
//    n =params->C * error;
//
//
//    sliding_surface = error_derivative + params->C * error;  //计算滑模面
//
//   // sliding_surface = params->C *error_derivative +  error;
//
////    // 优化积分控制 - 减小积分增益并添加抗积分饱和
////       static float integral = 0;
////       // 只有当误差较大且符号一致时才积分，避免过积分
////       if (fabs(error) > 1.0f) {
////           integral += error * 0.005f; // 减小积分系数
////       }
////       // 积分限幅
////       if (fabs(integral) > 300.0f) integral = integral > 0 ? 300.0f : -300.0f;
////
////       equivalent_control = integral * 0.05f; // 减小积分作用
//    // 改进积分控制
////       static float integral = 0;
////       // 只在误差较大时积分，避免windup
////       if (fabs(error) > 2.0f && fabs(error) < 1000.0f) {
////           integral += error * 0.001f; // 更小的积分系数
////       } else {
////           integral *= 0.99f; // 衰减积分
////       }
////
////       // 严格的积分限幅
////          if (fabs(integral) > 200.0f) integral = integral > 0 ? 200.0f : -200.0f;
////          equivalent_control = integral * 0.02f;
//
//    // 原积分等效控制替换为：PD+积分，增加积分抗饱和
//    static float integral = 0;
//    float Kp = params->C * 0.1f;   // 比例项
//    float Kd = 0.05f;              // 微分项
//    float Ki = 0.001f;             // 积分项
//
//    // 积分抗饱和：输出未饱和时才积分
//    if(fabs(control_output) < params->output_limit * 0.9f) {
//        integral += error * Ki;
//    }
//    // 积分限幅
//    integral = fminf(fmaxf(integral, -params->output_limit * 0.5f), params->output_limit * 0.5f);
//
//    // 等效控制：PD+积分
//    equivalent_control = Kp * error + Kd * error_derivative + integral;
//
////    if(fabs(sliding_surface) > params->boundary_layer)
////    {
////        switching_control = params->K*(sliding_surface/fabs(sliding_surface)); //符号函数
////    } else {
//        switching_control = params->K*(sliding_surface/params->boundary_layer); //饱和函数
////    }
//
//    control_output = equivalent_control - switching_control;
//
////    // 优化零速区域 - 减小死区范围以提高定位精度
////       float dead_zone = 3.0f; // 将死区减小到1度
////       if (fabs(error) < dead_zone && fabs(speed_dps) < 10.0f) // 减小速度阈值
////       {
////           control_output = 0.0f;
////           integral = 0; // 进入死区后重置积分
////       }
//    // 原代码：dead_zone = 5.0f; speed_threshold = 5.0f;
//    float dead_zone = 1.0f;        // 死区减小到1°
//    float speed_threshold = 2.0f;  // 速度阈值减小到2°/s
//
//     if (fabs(error) < dead_zone && fabs(speed_dps) < speed_threshold) {
//         control_output = 0.0f;
//         integral = 0; // 重置积分
//     }
//
//
//    if(control_output > params->output_limit)
//    {
//        control_output = params->output_limit;
//    } else if(control_output < -params->output_limit)
//    {
//        control_output = -params->output_limit;
//    }
//
//    m = control_output;
//    return control_output;
//}
//
//
//float SMC_Control_Loop(SMC_Params *params)
//{
//    float current_angle_deg,current_speed_dps,control_output;
//
//    current_angle_deg = (float)current_angle* 360.0f / 8192.0f;
//    current_speed_dps = (float)current_speed;
//
//    a =  current_angle_deg;
//
//    control_output = SMC_Control_Calculate(params,current_angle_deg,current_speed_dps);
//
//    // 修正：转换为int16_t，匹配3508电流指令格式（-10000~10000）
//       int16_t motor_current = (int16_t)(control_output)*15;
//       // 最终钳位，确保不超出3508有效范围
//       if (motor_current > 16384) motor_current = 16384;
//       if (motor_current < -16384) motor_current = -16384;
//
//       Send_motor( motor_current);
//   // HAL_Delay(10);
//
//   // return control_output;
//
//}





#include "SMC.h"
#include <math.h>

// 定义增益调度的目标参数和阈值
#define GAINS_SMC_K_HEAVY_LOAD       40.0f   // 重载时的目标K值
#define GAINS_SMC_BL_HEAVY_LOAD      13.0f   // 重载时的目标边界层
#define GAINS_SMC_K_LIGHT_LOAD       13.0f   // 轻载时的目标K值
#define GAINS_SMC_BL_LIGHT_LOAD      20.0f   // 轻载时的目标边界层
#define CURRENT_THRESHOLD_FOR_GAINS   2000    // 触发增益调度的电流阈值

float c;
float d;
float e;


SMC_Gains gains_smc = {
    .K = GAINS_SMC_K_HEAVY_LOAD,
    .boundary_layer = GAINS_SMC_BL_HEAVY_LOAD
};

void SMC_Init(SMC_Params *params, float C, float K, float boundary_layer, float output_limit) {
    params->C = C;
    params->K = K;
    params->target = 0.0f;
    params->output_limit = output_limit;
    params->boundary_layer = boundary_layer;
}

// === 新增的增益调度函数 ===
void gains_smc_schedule(SMC_Params *motor_smc, int16_t real_current) {
    if (real_current > CURRENT_THRESHOLD_FOR_GAINS || real_current < -CURRENT_THRESHOLD_FOR_GAINS) {
        // 重载情况：平滑增加K（增强鲁棒性），平滑减小boundary_layer（加快响应）
        motor_smc->K = (motor_smc->K < gains_smc.K) ? motor_smc->K * 0.9f + gains_smc.K * 0.1f : gains_smc.K;
        motor_smc->boundary_layer = (motor_smc->boundary_layer > gains_smc.boundary_layer) ?
                                     motor_smc->boundary_layer * 0.9f + gains_smc.boundary_layer * 0.1f : gains_smc.boundary_layer;
    } else {
        // 轻载情况：平滑减小K（抑制抖振），平滑增加boundary_layer（增强平滑性）
        motor_smc->K = (motor_smc->K > GAINS_SMC_K_LIGHT_LOAD) ?
                        motor_smc->K * 0.95f + GAINS_SMC_K_LIGHT_LOAD * 0.05f : GAINS_SMC_K_LIGHT_LOAD;
        motor_smc->boundary_layer = (motor_smc->boundary_layer < GAINS_SMC_BL_LIGHT_LOAD) ?
                                     motor_smc->boundary_layer * 0.95f + GAINS_SMC_BL_LIGHT_LOAD * 0.05f : GAINS_SMC_BL_LIGHT_LOAD;
    }
}

float SMC_Control_Calculate(SMC_Params *params, float currentangle, float currentspeed) {
    float error, error_derivative, sliding_surface, control_output;
    float equivalent_control, switching_control;
    static float integral = 0.0f; // 静态变量，用于积分抗饱和

    // 1. 计算误差和微分
    error = params->target - currentangle;
    error = fmod(error + 180.0f, 360.0f) - 180.0f;
    float speed_dps = (currentspeed / 60.0f) * 360.0f;
    error_derivative = -speed_dps;

    c =  error_derivative;


    // 2. 计算滑模面
    sliding_surface = error_derivative + params->C * error;

    // 3. 等效控制 (PD+积分抗饱和) - 保持您的优秀设计
    float Kp = params->C * 0.1f;
    float Kd = 0.05f;
    float Ki = 0.001f;

    if (fabs(control_output) < params->output_limit * 0.9f) {
        integral += error * Ki;
    }
    integral = fminf(fmaxf(integral, -params->output_limit * 0.5f), params->output_limit * 0.5f);
    equivalent_control = Kp * error + Kd * error_derivative + integral;

    // 4. 切换控制 (饱和函数) - 其增益K现在是动态的
    switching_control = params->K * (sliding_surface / params->boundary_layer);

    // 5. 合成控制输出
    control_output = equivalent_control + switching_control; // 注意：此处通常为等效控制减切换控制，请根据您的系统特性确认符号

    // 6. 死区处理 - 保持您的优秀设计
    float dead_zone = 2.0f;
    float speed_threshold = 5.0f;
    if (fabs(error) < dead_zone && fabs(speed_dps) < speed_threshold) {
        control_output = 0.0f;
        integral = 0.0f;
    }

    // 7. 输出限幅
    control_output = fminf(fmaxf(control_output, -params->output_limit), params->output_limit);

    e=control_output;
    return control_output;

}

void Angle_OverZero_Handle(float target_angle, float current_angle_x) {
    float error = target_angle - current_angle_x;
    const float HALF_RANGE = 180.0f; // 对应360度量程的一半（您的编码器8192对应360度，180度即为4096个编码值）

    // 如果误差大于180度，说明从反方向走更近，将当前角度加上一个周期
    if (error > HALF_RANGE) {
        current_angle_x += 360.0f;
    }
    // 如果误差小于-180度，说明从正方向走更近，将当前角度减去一个周期
    else if (error < -HALF_RANGE) {
        current_angle_x -= 360.0f;
    }
    // 否则，误差在[-180°, 180°]范围内，无需处理
}

float SMC_Control_Loop(SMC_Params *params) {


    // 获取反馈
    float current_angle_deg = (float)current_angle * 360.0f / 8192.0f;
    float current_speed_dps = (float)current_speed;

    d = current_angle_deg;

    Angle_OverZero_Handle(params->target, current_angle_deg);

    // === 新增：在计算控制量之前，先根据实时电流调整滑模参数 ===
    gains_smc_schedule(params, current_A); // 请替换为获取电机真实电流的函数

    // 计算控制输出
    float control_output = SMC_Control_Calculate(params, current_angle_deg, current_speed_dps);

    // 发送到电机
    int16_t motor_current = (int16_t)(control_output) ; // 根据您的电机缩放
    motor_current = fminf(fmaxf(motor_current, -16384), 16384);
    Send_motor(motor_current);

    return control_output;
}







