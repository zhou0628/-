#ifndef __DHT11_H__
#define __DHT11_H__

#include "config.h"

#define DHT    P46

#define DHT_PORT    GPIO_P4
#define DHT_PIN     GPIO_Pin_6

void DHT11_init();

int8 DHT11_get_info(float* humidity, float* temperature);

#endif