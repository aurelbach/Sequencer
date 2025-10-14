#ifndef SMALL_FUNCTIONS_H
#define SMALL_FUNCTIONS_H

#include "main.h"  // Inclut les définitions STM32 (GPIOx, etc.)
#include <stdint.h>

// Qui lit les 3 capteurs Hall
void ReadHallSensors(uint8_t* pin1, uint8_t* pin2, uint8_t* pin3);

#endif
