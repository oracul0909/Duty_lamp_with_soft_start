#ifndef PWM_H
#define PWM_H

#include <avr/io.h>
#include <stdbool.h>

#define PWM_VAL		OCR0B					// значение ШИМ регистра B (PB1)
#define PWM_MIN		0x00U					// значение регистра (0..149)
#define PWM_TOP		0x95U					// значение регистра (0..149)
#define PWM_STEPS	(PWM_TOP + 1)			// количество уровней (PWM_TOP + 1) × 64 такта = 9600 = 1 мс



#ifdef __cplusplus
extern "C" {
#endif

void Tim_0_init(void);

void PWM_start(void);
void PWM_stop(void);
bool PWM_up(uint16_t timeout);
bool PWM_down(uint16_t timeout);
bool ramp_tick(uint16_t timeout);

void timer_restart(void);
bool check_timeout(uint16_t timeout);

#ifdef DEBUG
void timer_test(void);
void PWM_test(uint16_t timeout);
#endif

#ifdef __cplusplus
}
#endif

#endif // PWM_H