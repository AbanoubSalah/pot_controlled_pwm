/**
 * @file pwm_engine.h
 * @author Abanoub Salah
 * @brief Manage PWM engine.
 * * This module handles DMA initialization and
 * manages PWM duty cycle setting.
 */
#ifndef PWM_ENGINE_H
#define PWM_ENGINE_H

// Constants for 5kHz @ 13-bit resolution
#define PWM_TIMER              LEDC_TIMER_0
#define PWM_MODE               LEDC_LOW_SPEED_MODE
#define PWM_CHANNEL            LEDC_CHANNEL_0
#define PWM_DUTY_RES           LEDC_TIMER_13_BIT 
#define PWM_FREQUENCY          (5000) 
#define PWM_MAX_DUTY           (8191) // (2^13) - 1

/**
 * @brief Initialize the PWM engine.
 * * Configure timer for PWM using ledc driver and
 * configure it's channel returning installation of fade
 * function state.
 *
 * @param gpio_num GPIO number for PWM output.
 * @return
 * - ESP_OK Success
 * - ESP_ERR_INVALID_ARG Intr flag error
 * - ESP_ERR_NOT_FOUND Failed to find available interrupt source
 * - ESP_ERR_INVALID_STATE Fade function already installed
 */
esp_err_t pwm_engine_init(int gpio_num);

/**
 * @brief Update the duty cycle
 * * Set and update duty cycle using ledc driver.
 *
 *  @param duty Duty cycle, the range is [0, 8191].
 * @return
 * - ESP_OK Success
 * - ESP_ERR_INVALID_ARG Parameter error
 * 
 */
esp_err_t pwm_engine_set_duty(uint32_t duty);

#endif