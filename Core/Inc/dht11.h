#ifndef SRC_DHT11_H_
#define SRC_DHT11_H_

#include "stm32f1xx_hal.h"

#define DHT11_ERROR 0
#define DHT11_OK 1
#define DHT11_PIN_INPUT 0
#define DHT11_PIN_OUTPUT 1
#define DHT11_TIMEOUT 100


typedef struct
{
	GPIO_TypeDef* port;
	uint32_t pin;
	TIM_HandleTypeDef *htim;
	float temperature;
	float humidity;
}DHT11_t;

void DHT11_Begin(DHT11_t* dht11, GPIO_TypeDef* port, uint32_t pin, TIM_HandleTypeDef* htim);
uint8_t DHT11_Read(DHT11_t* dht11);
 void DHT11_ConfigPin(DHT11_t* dht11, uint8_t pinMode);
 void DHT11_Delay_Us(DHT11_t* dht11, uint32_t delay);
 uint8_t DHT11_Parser(DHT11_t* dht11, uint8_t data[5]);
 uint8_t DHT11_Expect_Pulse (DHT11_t* dht11, uint8_t level);

#endif /* SRC_DHT11_H_ */
