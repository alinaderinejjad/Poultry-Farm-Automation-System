/*
 * app.h
 *
 *  Created on: Feb 15, 2026
 *      Author: Ali
 */

#ifndef SRC_APP_H_
#define SRC_APP_H_
#endif /* SRC_APP_H_ */

#include <stdint.h>          // uint8_t, uint16_t
#include "stm32l0xx_hal.h"   // GPIO_TypeDef
#include "main.h"


/* number of channels */
#define NUM_INP_PINS   5
#define NUM_OUT_PINS  6
#define HEARTBEAT_TIMEOUT_MS   60000U
#define HEART_BEAT_GPIO_Port	GPIOB
#define HEART_BEAT_Pin	GPIO_PIN_10





///////////////Define onboard components pins  begin ////////////////////
//red led
#define ERROR_LED_Pin GPIO_PIN_0
#define ERROR_LED_Port GPIOB

//green led
#define OBAY_LED_Pin GPIO_PIN_1
#define OBAY_LED_Port GPIOB


//BLUE led
#define STM_HEARBEAT_LED_Pin GPIO_PIN_11
#define STM_HEARBEAT_LED_Port GPIOB



//YELLOW led
#define FIRE_LED_Pin GPIO_PIN_3
#define FIRE_LED_Port GPIOB



//WHITE led
#define COMUNICATION_LED_Pin GPIO_PIN_4
#define COMUNICATION_LED_Port GPIOB




//ONBOARD BUZZER
#define ONBOARD_BUZZER_Pin GPIO_PIN_8
#define ONBOARD_BUZZER_Port GPIOA
///////////////Define onboard components pins  end ////////////////////
///////////////Define external components pins  begin /////////////////
///////////////Define external components pins  end ///////////////////
typedef struct
{
    GPIO_TypeDef *port;
    uint16_t pin;
} gpio_pin_t;

/* API */
void App_Init(void);
void App_SPI_Process(uint8_t *rx);
void App_Loop(void);
void Fail_Safe_Drive(void);
void LED_Play(void);
void App_test(void);

