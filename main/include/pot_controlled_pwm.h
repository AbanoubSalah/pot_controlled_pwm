/**
 * @file pot_controlled_pwm.h
 * @author Abanoub Salah
 * @brief ESP32-S3 High-Performance ADC-to-PWM Bridge via GDMA.
 * @version 1.0
 * @date 2026-03-17
 */
#ifndef POT_CONTROLLED_PWM_H
#define POT_CONTROLLED_PWM_H

#define PWM_PIN_NUM (2)
#define CALIBRATE_BUTTON_GPIO (46)
#define CALIB_WINDOW_IN_100MS (30) // Ex. 30 -> 30*100ms = 3sec
#define CALIB_DURATION_IN_MS (5000)

#endif