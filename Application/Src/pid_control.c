/*
 * delay.c
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#include <pid_control.h>
#include "math.h"
//根据你的测量波动范围来定
//这边我为电压测量加了滤波 | 值的波动范围比较小
#define KP_Fault_Tolerance_Range        0.003
#define KI_Fault_Tolerance_Range        0.003
#define KD_Fault_Tolerance_Range        0.003

#define Error_Estimate 500
#define Error_Measure  30

Kalman filter_rp1;
Kalman filter_rp2;
Kalman filter_rp3;
Kalman filter_rp4;
PID pid;

static void pidcontrol(float output) {
//    if((int)PID_Target_Get() == 0){
//        Motor_set_PWM(0);
//    }else{
//        Motor_set_PWM((int)output);
//    }
    Motor_set_PWM((int) output);
}
static float pidGearshiftIntegral(float error){
//    return 1.0/(0.2 * fabs(error) + 1);
    return 1;
}
void pid_contorl_init(void){
    //Motor init
    Motor_init();
    //PID init
    PID_Init(&pid,0.5, 0.2, 0,5, 100,0.6,3,pidcontrol,pidGearshiftIntegral);
    //Encoder init
    Encoder_init();
    //RP init
    Kalman_Error_Set(&filter_rp1,Error_Estimate,Error_Measure);
    Kalman_Error_Set(&filter_rp2,Error_Estimate,Error_Measure);
    Kalman_Error_Set(&filter_rp3,Error_Estimate,Error_Measure);
    Kalman_Error_Set(&filter_rp4,Error_Estimate,Error_Measure);
    RP_init();
}
void RP_Read_And_filter_RUN(void){
    RP_Read_block();
    Kalman_calculate(&filter_rp1,(float )RP_Get_value(1));
    Kalman_calculate(&filter_rp2,(float )RP_Get_value(2));
    Kalman_calculate(&filter_rp3,(float )RP_Get_value(3));
    Kalman_calculate(&filter_rp4,(float )RP_Get_value(4));
}
void pid_control(void) {
//    //定位置控制
//    PID_Parameter_Set(&pid,
//                      (float) (filter_rp1.value.estimate.current / 4095.0 * 0.5),
//                      (float) (filter_rp2.value.estimate.current / 4095.0 * 0.5),
//                      (float) (filter_rp3.value.estimate.current / 4095.0 * 0.5));
//    PID_Target_Set(&pid,
//                   (float) (filter_rp4.value.estimate.current / 4095.0 * 816 - 408));
    //定速控制
    PID_Parameter_Set(&pid,
                      (float) (filter_rp1.value.estimate.current / 4095.0 * 0.5),
                      (float) (filter_rp2.value.estimate.current / 4095.0 * 0.5),
                      (float) (filter_rp3.value.estimate.current / 4095.0 * 0.5));
    PID_Target_Set(&pid,
                   (float) (filter_rp4.value.estimate.current / 4095.0 * 400 - 200));

    if ((fabs((double) (filter_rp1.value.estimate.current)) <= KP_Fault_Tolerance_Range)) {
        pid.parameter.kp = 0;
    }
    if ((fabs((double) (filter_rp2.value.estimate.current)) <= KI_Fault_Tolerance_Range)) {
        pid.parameter.ki = 0;
    }
    if ((fabs((double) (filter_rp3.value.estimate.current)) <= KD_Fault_Tolerance_Range)) {
        pid.parameter.kd = 0;
    }
}
