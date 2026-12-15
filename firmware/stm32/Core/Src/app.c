/*
 * app.c
 *
 *  Created on: Feb 15, 2026
 *      Author: Ali
 */
#include "app.h"


extern SPI_HandleTypeDef hspi1;
extern ADC_HandleTypeDef hadc;
extern UART_HandleTypeDef huart1;

extern uint8_t spi_rx[3];
uint8_t spi_tx;



static uint8_t obey = 1;                 // Initial mode: accept remote commands.
static uint32_t esp_hb_last_toggle_ms = 0;
static GPIO_PinState esp_hb_last_state;
static volatile uint8_t spi_cmd_ready = 0;




static uint32_t stm_hb_last_toggle_ms = 0;
static uint32_t Cmunication_led_blink_time=0;


gpio_pin_t inp_pins[NUM_INP_PINS] =
{
    {GPIOB, GPIO_PIN_5},   // Channel 0: thermostat input.
    {GPIOB, GPIO_PIN_6},   // Channel 1: heater activity feedback.
    {GPIOB, GPIO_PIN_7},   // Channel 2: heater fault feedback.
    {GPIOB, GPIO_PIN_8},   // Channel 3.
    {GPIOB, GPIO_PIN_9},   // Channel 4.
};

/* ================= OUTPUT PINS ================= */
gpio_pin_t out_pins[NUM_OUT_PINS] =
{
    {GPIOA, GPIO_PIN_11},   // Channel 0: heater command.
    {GPIOA, GPIO_PIN_12},   // Channel 1: siren (pin-map designation).
    {GPIOB, GPIO_PIN_12},   // Channel 2.
    {GPIOB, GPIO_PIN_13},	// Channel 3.
	{GPIOB, GPIO_PIN_14}, 	// Channel 4.
	{GPIOB, GPIO_PIN_15}, 	// Channel 5.
};

/* Continuous output activation for bench diagnostics only. */
void App_test()
{
	while(1)
	{
	HAL_GPIO_WritePin(ERROR_LED_Port,ERROR_LED_Pin,GPIO_PIN_SET);// Red fault indicator.
	HAL_GPIO_WritePin(OBAY_LED_Port,OBAY_LED_Pin,GPIO_PIN_SET);	// Green remote-control indicator.
	HAL_GPIO_WritePin(STM_HEARBEAT_LED_Port,STM_HEARBEAT_LED_Pin,GPIO_PIN_SET);	// Blue heartbeat indicator.
	HAL_GPIO_WritePin(FIRE_LED_Port,FIRE_LED_Pin,GPIO_PIN_SET);	// Yellow heater indicator.
	HAL_GPIO_WritePin(COMUNICATION_LED_Port,COMUNICATION_LED_Pin,GPIO_PIN_SET);// White communication indicator.
	HAL_GPIO_WritePin(ONBOARD_BUZZER_Port,ONBOARD_BUZZER_Pin,GPIO_PIN_SET);// Onboard buzzer.

	for (int ii=0;ii<6;ii++)
	{
	HAL_GPIO_WritePin(out_pins[ii].port,out_pins[ii].pin,GPIO_PIN_SET); // Activate each output during the diagnostic.
	}

	}
}

void App_Init(void)
{
    HAL_ADC_Start(&hadc);

    esp_hb_last_state = HAL_GPIO_ReadPin(HEART_BEAT_GPIO_Port,
                                     HEART_BEAT_Pin);
    esp_hb_last_toggle_ms = HAL_GetTick();
    stm_hb_last_toggle_ms = HAL_GetTick();



}





static void Heartbeat_Check(void)
{
    GPIO_PinState current =
        HAL_GPIO_ReadPin(HEART_BEAT_GPIO_Port, HEART_BEAT_Pin);

    /* Detect a heartbeat transition. */
    if (current != esp_hb_last_state)
    {
        esp_hb_last_state = current;
        esp_hb_last_toggle_ms = HAL_GetTick();
        obey = 1;   // Enable remote control when heartbeat resumes.
    }

    /* Check the elapsed time since the last heartbeat transition. */
    if ((HAL_GetTick() - esp_hb_last_toggle_ms) > HEARTBEAT_TIMEOUT_MS)
    {
        obey = 0;   // Select local thermostat control.
    }
}





void APP_SPI_Process(uint8_t *rx)
{
    uint8_t cmd     = rx[0];   // Command: 'r' (read) or 'w' (write).
    uint8_t channel = rx[1];   // Channel number.
    uint8_t value = rx[2];   // Output value for write commands.

    char buf[64];
    channel--;	// Convert the one-based protocol channel to a zero-based array index.
    snprintf(buf, sizeof(buf),
             "SPI RX -> cmd:%c ch:%d val:%d\r\n",
             rx[0], rx[1], rx[2]);
    HAL_UART_Transmit(&huart1, (uint8_t*)buf, strlen(buf), HAL_MAX_DELAY);


    /* ---------- READ COMMAND ---------- */
    if (cmd == 'r')
    {
        if (channel < NUM_INP_PINS)
        {
            spi_tx = HAL_GPIO_ReadPin(inp_pins[channel].port,inp_pins[channel].pin);
        }
        else
        {
            spi_tx = 0xFF; // Invalid-channel response.
        }

        HAL_SPI_Transmit_IT(&hspi1, &spi_tx, 1);
    }

    /* ---------- WRITE COMMAND ---------- */
    else if (cmd == 'w'&& obey==1)
    {
        if (channel < NUM_OUT_PINS)
        {
        	if (value == 0)
        	{
        		HAL_GPIO_WritePin(out_pins[channel].port,
                        		  out_pins[channel].pin,
								  GPIO_PIN_RESET);
        	}
        	else
        	{
        		HAL_GPIO_WritePin(out_pins[channel].port,
                        		  out_pins[channel].pin,
								  GPIO_PIN_SET);
        	}
        }

    }
}




void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        spi_cmd_ready = 1;   // Notify the main loop of a received frame.
        HAL_SPI_Receive_IT(&hspi1, spi_rx, 3);// Re-arm interrupt-driven reception for the next frame.
		HAL_GPIO_WritePin(COMUNICATION_LED_Port,COMUNICATION_LED_Pin,GPIO_PIN_SET);
		Cmunication_led_blink_time= HAL_GetTick();
    }
}




void Fail_Safe_Drive(void)
{
	HAL_GPIO_WritePin(out_pins[0].port,out_pins[0].pin,HAL_GPIO_ReadPin(inp_pins[0].port,inp_pins[0].pin)); // Drive the heater command from the local thermostat.
}

void LED_Play(void)
{
if (obey==1)
{
	HAL_GPIO_WritePin(ERROR_LED_Port,ERROR_LED_Pin,GPIO_PIN_RESET);// Red fault indicator.
	HAL_GPIO_WritePin(OBAY_LED_Port,OBAY_LED_Pin,GPIO_PIN_SET);	// Green remote-control indicator.
	HAL_GPIO_WritePin(ONBOARD_BUZZER_Port,ONBOARD_BUZZER_Pin,GPIO_PIN_RESET);// Onboard buzzer.
	HAL_GPIO_WritePin(out_pins[2].port,out_pins[2].pin,GPIO_PIN_RESET); // Alarm output; verify channel against the board pin map.
}
else
{
	HAL_GPIO_WritePin(ERROR_LED_Port,ERROR_LED_Pin,GPIO_PIN_SET);// Red fault indicator.
	HAL_GPIO_WritePin(OBAY_LED_Port,OBAY_LED_Pin,GPIO_PIN_RESET);	// Green remote-control indicator.
	HAL_GPIO_WritePin(ONBOARD_BUZZER_Port,ONBOARD_BUZZER_Pin,GPIO_PIN_SET);// Onboard buzzer.
	HAL_GPIO_WritePin(out_pins[2].port,out_pins[2].pin,GPIO_PIN_SET); // Alarm output; verify channel against the board pin map.
}

HAL_GPIO_WritePin(FIRE_LED_Port,FIRE_LED_Pin,HAL_GPIO_ReadPin(out_pins[0].port,out_pins[0].pin)); // Yellow heater-command indicator.
if (HAL_GetTick()-stm_hb_last_toggle_ms>500)
{
		stm_hb_last_toggle_ms=HAL_GetTick();
		HAL_GPIO_TogglePin(STM_HEARBEAT_LED_Port,STM_HEARBEAT_LED_Pin);
}

if (HAL_GetTick()-Cmunication_led_blink_time>200)
{
	HAL_GPIO_WritePin(COMUNICATION_LED_Port,COMUNICATION_LED_Pin,GPIO_PIN_RESET);
}

}

void App_Loop(void)
{
    Heartbeat_Check();
    LED_Play();
    if (obey == 0)
    {
        if (spi_cmd_ready)
        {
            spi_cmd_ready = 0;
            APP_SPI_Process(spi_rx);
        }
        Fail_Safe_Drive();
    }
    else if (obey == 1)
    {
        if (spi_cmd_ready)
        {
            spi_cmd_ready = 0;
            APP_SPI_Process(spi_rx);
        }
    }


}

