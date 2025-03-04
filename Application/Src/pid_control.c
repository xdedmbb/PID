/*
 * delay.c
 *
 *  Created on: Jul 14, 2024
 *      Author: 废话文学创始人
 *     version: v1.0
 */

#include <pid_control.h>


#define Error_Estimate 500
#define Error_Measure  30

Kalman filter_rp1;
Kalman filter_rp2;
Kalman filter_rp3;
Kalman filter_rp4;

static void pidcontrol(float output) {
//    if((int)PID_Target_Get() == 0){
//        Motor_set_PWM(0);
//    }else{
//        Motor_set_PWM((int)output);
//    }
    Motor_set_PWM((int) output);
}
void pid_contorl_init(void){
    //Motor init
    Motor_init();
    //PID init
    PID_Init(0.5, 0.2, 0, pidcontrol);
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
void pid_control(void){
    PID_Parameter_Set((float )(filter_rp1.value.estimate.current / 4095.0 * 0.5),
                      (float )(filter_rp2.value.estimate.current / 4095.0 * 0.5),
                      (float )(filter_rp3.value.estimate.current / 4095.0 * 0.5));
    PID_Target_Set((float )(filter_rp4.value.estimate.current / 4095.0 * 816 -408));
}