#include "ADC.h"
#include <avr/interrupt.h>

uint8_t adc_cur;
volatile uint8_t adc_results[ADC_CH_COUNT];
uint8_t adc_default_level[ADC_CH_COUNT] = {	SENS_DEFAULT_LEVEL,
											SOFT_TIME_DEFAULT_LEVEL,
											0,
											WORK_TIME_DEFAULT_LEVEL	};

/*
Инициализация АЦП
*/
void ADC_init(void) {
    cli();											// выкл прерывания

    ADMUX = 0x00;									//очистить регистры
    ADCSRA = 0x00;

    ADMUX |= (0 << REFS0) |							// VCC - опорное напряжение
             (1 << ADLAR);							// представление результата слева

    ADCSRA |= (1 << ADEN) |							// вкл АЦП
		      (1 << ADIE) |							// вкл прерывание по завершению преобразования
			  (1 << ADPS2) | (1 << ADPS1);			// делитель 64 (при 9.6 МГц → 150 кГц)

	//убираем для экономии флэша
    //sei();											// вкл прерывания
}

/*
Запуск АЦП
*/
void ADC_start(void) {
	cli();											// выкл прерывания

    adc_cur = 0;
	SET_ADC_CHANNEL(adc_cur);
    START_ADC_CONVERSION();

    sei();											// вкл прерывания
}

/*
Значение уровня освещенности (0.. 255)
*/
inline uint8_t get_light_level() {
	return adc_results[ADC_CH_FOTO];
}

/*
Преобразование сырых значений потенциометра в уровни (1.. 8)
*/
uint8_t get_adc_level(adc_ch ch) {
	uint8_t adc = adc_results[ch];
	if(adc < ADC_JITTER_LEVEL) {					// без потенциометра
		return adc_default_level[ch];
	}
	return ((adc >> 5) + 1);
}

/*
Время плавного пуска по уровням с равным интервалом (мс)
*/
inline uint16_t get_soft_time() {
	return (get_adc_level(ADC_CH_SOFT) * SOFT_TIME_LEVEL_INTERVAL);
}

/*
Время работы во включенном состоянии по массиву интервалов
*/
inline uint8_t get_work_time() {
	//return (work_interval[work_time_level()]);
	uint8_t lvl = get_adc_level(ADC_CH_WORK);
	return (lvl * lvl);
}

#ifdef DEBUG
#include "uart13.h"
void ADC_test(void) {
	for(uint8_t i = 0; i < ADC_CH_COUNT; ++i) {
		uart_send_u8(adc_results[i]);
		uart_send('\r');
		uart_send('\n');
	}
	uart_send('\n');
}
#endif


//непрерывный опрос активных каналов АЦП
ISR(ADC_vect) {
	*(adc_results + adc_cur) = ADCH;					//схраняем значение для текущего канала
	
	adc_cur = (adc_cur + 1) & 0x03U;
    ADMUX = ((ADMUX & ~0x03U)) | adc_cur;			//меняем канал в настройках АЦП
	
    START_ADC_CONVERSION();							//запускаем преобразование
}