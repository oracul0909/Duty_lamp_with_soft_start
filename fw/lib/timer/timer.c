#include "timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include "utils.h"


volatile uint16_t ms_count;			// счетчик миллисекунд

//PIR -> PB0 -> OC0A
//LED -> PB1 -> OCOB

/*
Инициализация таймера на PB1 в режиме Fast PWM
с прерыванием по переполнению раз в 1 мс на OC0A
*/
void Tim_0_init(void) {
	cli();
	TCCR0A = 0x00U;
    TCCR0B = 0x00U;

    TCCR0A |= (0 << COM0A1) | (0 << COM0A0) |		// OC0A - без изменений (GPIO на PB1)
			  (1 << WGM01) | (1 << WGM00);			// Fast PWM, TOP на OCR0A
	
    TCCR0B |= (1 << WGM02) |						// режим 7
			  (1 << CS01) | (1 << CS00);			// делитель частоты /64
	
	OCR0A = PWM_TOP;
	PWM_VAL = PWM_MIN;
	TIMSK0 = (1 << TOIE0);							// прерывание переполнения
	sei();
}

/*
значение счетчика без запрета прерываний
*/
static inline uint16_t get_millis(void) {
	return u16_read_stable(ms_count);
}

volatile uint16_t time_point;

inline void timer_restart(void) {
	time_point = get_millis();
}

bool check_timeout(uint16_t timeout){
	return (get_millis() - time_point > timeout);
}

/*
Запуск PWM в Compare Match и очисткой на TOP с минимальным заполнением
*/
inline void PWM_start(void) {
    TCCR0A |= (1 << COM0B1);						// OC0B - неинвертированный Compare Match
    PWM_VAL = PWM_MIN;								// заполнение ШИМ (0x00 - нет, 0xFF - макс)
}

inline void PWM_stop(void) {
    TCCR0A &= ~((1 << COM0B1) | (1 << COM0B0));		// OC0B отключен (GPIO на PB0)
}

bool ramp_tick(uint16_t timeout) {
	static uint16_t ramp_acc;
    ramp_acc += PWM_STEPS;
    if (ramp_acc >= timeout) {
        ramp_acc -= timeout;
        return true;
    }
	return false;
}

bool PWM_up(uint16_t timeout) {
	if(check_timeout(1) && PWM_VAL < PWM_TOP) {
		timer_restart();
		if(ramp_tick(timeout)) PWM_VAL++;
		return false;
	}
	return true;
}

bool PWM_down(uint16_t timeout) {
	if(check_timeout(1) && PWM_VAL > PWM_MIN) {
		timer_restart();
		if(ramp_tick(timeout)) PWM_VAL--;
		return false;
	}
	return true;
}

#ifdef DEBUG
void timer_test(void) {
	uint8_t static flag = 0;
	if(check_timeout(1000) && flag == 0) {
		PORTB |= (1 << PB1);
		timer_restart();
		flag = 1;
	}
	if(check_timeout(1000) && flag == 1) {
		PORTB &= ~(1 << PB1);
		timer_restart();
		flag = 0;
	}
}

void PWM_test(uint16_t timeout) {
	uint8_t static flag = 0;
	if(check_timeout(1) && flag == 0) {
		timer_restart();
		if(ramp_tick(timeout)) {
			PWM_VAL++;
		}
		if(OCR0B >= PWM_STEPS) {	
			flag = 1;
		}
	}
	if(check_timeout(1) && flag == 1) {
		timer_restart();
		if(ramp_tick(timeout)) {
			PWM_VAL--;
		}
		if(OCR0B == 0x00U) {	
			flag = 0;
		}
	}
}
#endif	// DEBUG

//непрерывный 16-битный счетчик по переполнению таймера
ISR(TIM0_OVF_vect)
{
    ms_count++;
}




