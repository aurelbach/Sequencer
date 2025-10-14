#include "main.h"
#include "motor.h"

extern TIM_HandleTypeDef htim2;
extern uint16_t dutyCycle;



// Definition de macro pour accelerer l'execution du code
#define DISABLE_ALL_PWM()  do { \
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0); \
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 0); \
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0); \
} while(0)

#define RESET_ALL_LOW()  do { \
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2, GPIO_PIN_RESET); \
} while(0)



// LookUp table pour sens horaire (moteurDir == 1)
static const CommutationStep commutationCW[8] = {
    [0] = {0XFF, 0},              // invalid (000)
    [1] = {TIM_CHANNEL_1, GPIO_PIN_2}, // 001
    [2] = {TIM_CHANNEL_2, GPIO_PIN_0}, // 010
    [3] = {TIM_CHANNEL_2, GPIO_PIN_2}, // 011
    [4] = {TIM_CHANNEL_3, GPIO_PIN_1}, // 100
    [5] = {TIM_CHANNEL_1, GPIO_PIN_1}, // 101
    [6] = {TIM_CHANNEL_3, GPIO_PIN_0}, // 110
    [7] = {0XFF, 0}               // invalid (111)
};

// LookUp table pour sens antihoraire (moteurDir == 0)
static const CommutationStep commutationCCW[8] = {
    [0] = {0XFF, 0},
    [1] = {TIM_CHANNEL_3, GPIO_PIN_0},
    [2] = {TIM_CHANNEL_1, GPIO_PIN_1},
    [3] = {TIM_CHANNEL_3, GPIO_PIN_1},
    [4] = {TIM_CHANNEL_2, GPIO_PIN_2},
    [5] = {TIM_CHANNEL_2, GPIO_PIN_0},
    [6] = {TIM_CHANNEL_1, GPIO_PIN_2},
    [7] = {0XFF, 0}
};

void Commutation(uint8_t hallState, int moteurDir)
	{
			//Choix de la table selon le sens de rotation
	    const CommutationStep *table = moteurDir ? commutationCW : commutationCCW;
	    	//On récupère l'entrée correspondant au code Hall (0..7)
	    const CommutationStep *step = &table[hallState];

	    if (step->highChannel == 0XFF) {return;} //état invalide des capteurs

	    //On met tout à 0 pour éviter le court-circuit
	    DISABLE_ALL_PWM();
	    RESET_ALL_LOW();

	    //Activer le chanel PWM sélectionné avec le duty souhaité
	    __HAL_TIM_SET_COMPARE(&htim2, step->highChannel, dutyCycle);
	     //Activer la broche low correspondante (la mettre à 1 pour fermer le bas)
	    HAL_GPIO_WritePin(GPIOD, step->lowPin, GPIO_PIN_SET);
	    }
