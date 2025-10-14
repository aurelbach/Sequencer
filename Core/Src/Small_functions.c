#include "small_functions.h"
#include "main.h"

// Fonction qui lit l'état de 3 capteurs Hall
inline void ReadHallSensors(uint8_t* H1, uint8_t* H2, uint8_t* H3)
{
/* H1 = PD15
 * H2 = PD14
 * H3 = PD13 */
    *H1 = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_15);
    *H2 = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_14);
    *H3 = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_13);
}
