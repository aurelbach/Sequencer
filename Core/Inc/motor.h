#ifndef MOTOR_H
#define MOTOR_H

#include "main.h"  // Inclut les définitions STM32 (GPIOx, etc.)
#include <stdbool.h>
#include <stdint.h>

typedef struct {  //Creation d'un type nomme CummutationStep. Variable contenant 2 champs.
    uint8_t highChannel;
    uint8_t lowPin;
}CommutationStep;



// Definition de macro pour accelerer l'execution du code
#define DISABLE_ALL_PWM()  do { \
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0); \
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 0); \
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0); \
} while(0)

#define RESET_ALL_LOW()  do { \
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2, GPIO_PIN_RESET); \
} while(0)

extern TIM_HandleTypeDef htim2;
extern uint16_t dutyCycle;


void Commutation(uint8_t hallState, int moteurDir);

#endif
