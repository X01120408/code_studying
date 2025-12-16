#ifndef __M3508_H
#define __M3508_H


#include "main.h"

extern int16_t current_speed;
extern int16_t current_angle;
extern int16_t current_A;

void Send_motor(int16_t speed);
void Send_motor2(uint16_t speed2);
void Send_Motor(uint16_t speed,uint16_t speed2);
uint16_t  Receive_motor(void);
uint16_t Receive_motor2(void);
uint16_t Use_Receive_motor(void);
uint16_t Use_Receive_motor2(void);
void CAN_FilterConfig();


//extern  uint16_t current_speed2;
#endif
