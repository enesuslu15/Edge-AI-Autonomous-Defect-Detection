#ifndef MOTOR_H
#define MOTOR_H

#include "main.h"

void Motor_Init(void);
void Motor_SetSpeed(uint8_t speed_percent); // 0-100 arası hız
void Motor_SetDirection(uint8_t forward);
void Motor_Stop(void);
void Motor_SoftStop(void); // Yumuşak duruş

#endif // MOTOR_H
