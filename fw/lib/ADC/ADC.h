#ifndef ADC_H
#define ADC_H

#include "stdint.h"
/*
Время работы во включенном состоянии по массиву интервалов
*/

/*
MUX[1:0]	-	Single Ended Input
	00		-	ADC0 (PB5) RESET
	01		-	ADC1 (PB2)
	10		-	ADC2 (PB4)
	11		-	ADC3 (PB3)
*/

//макросы для быстрого управления АЦП
#define SET_ADC_CHANNEL(ch)				(ADMUX |= ((ADMUX & ~0x03U) | (ch)))
#define START_ADC_CONVERSION()			(ADCSRA |= (1 << ADSC))

//макросы настройки временных уровней и интервалов
#define ADC_JITTER_LEVEL 10
#define SENS_DEFAULT_LEVEL 3
#define SOFT_TIME_DEFAULT_LEVEL 4
#define WORK_TIME_DEFAULT_LEVEL 2
#define SOFT_TIME_LEVEL_INTERVAL 250


typedef enum {
	ADC_CH_FOTO,			//ADC0
	ADC_CH_SOFT,			//ADC1
	ADC_CH_SENS,			//ADC2
	ADC_CH_WORK,			//ADC3
	ADC_CH_COUNT
} adc_ch;

#ifdef __cplusplus
extern "C" {
#endif

void ADC_init(void);
void ADC_start(void);
void ADC_test(void);

uint8_t get_light_level(void);
uint16_t get_soft_time(void);
uint8_t get_work_time(void);
uint8_t get_adc_level(adc_ch ch);

#ifdef __cplusplus
}
#endif

#endif // ADC_H