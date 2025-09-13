/***************************************************************************//**
 * @file main.c
 * @brief main() function.
 *
 *  Created on: Sep 28, 2024
 *      Author: HS
 *
 ******************************************************************************/

#include "pwm.h"
#include "sl_udelay.h"

#define PWM_PORT        gpioPortC
#define PWM_PIN         6

void servoSetAngle (uint8_t angle)
{
    if (angle > 180) {
        return;
    }
    uint16_t dutyCycle = 50 + angle * 100 / 360;
    pwm_setDutyCycle(TIMER0, 0, dutyCycle);
}

int main(void)
{
  CMU_ClockSelectSet(cmuClock_SYSCLK, cmuSelect_HFXO);
  CMU_ClockSelectSet(cmuClock_EM01GRPACLK, cmuSelect_HFXO);
  CMU_ClockEnable(cmuClock_GPIO, true);
  CMU_ClockEnable(cmuClock_TIMER0, true);

  PWM_INIT_S pwmInit = {
      .pwmFreq = 50,
      .numOfChsUsed = 1,
      .ch[0] = {
          .port = PWM_PORT,
          .pin = PWM_PIN,
          .dutyCycle1000 = 0,
      },
  };
  pwm_init(TIMER0, &pwmInit);
  pwm_start(TIMER0);

  while (1) {
      servoSetAngle(0);
      for (int i = 0; i < 2000; i++) {
          sl_udelay_wait(1000);
      }
      servoSetAngle(180);
      for (int i = 0; i < 2000; i++) {
          sl_udelay_wait(1000);
      }
  }

}
