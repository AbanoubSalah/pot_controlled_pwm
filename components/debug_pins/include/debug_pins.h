/**
 * @file debug_pins.h
 * @author Abanoub Salah
 * @brief Debug module.
 * * This module handles debugging code using pins
 * toggling for different modules.
 */
#ifndef DEBUG_PINS_H
#define DEBUG_PINS_H

#include "driver/gpio.h"
#include "sdkconfig.h"

// Define the GPIO numbers in one place
#define DEBUG_PIN_ADC_INTERRUPT (3)
#define DEBUG_PIN_PWM_TASK      (4)

// Conditional Macro for toggling
#ifdef CONFIG_ENABLE_DEBUG_PINS
    #define DEBUG_GPIO_SET(pin)    gpio_set_level(pin, 1)
    #define DEBUG_GPIO_CLR(pin)    gpio_set_level(pin, 0)
#else
    // Compiles to nothing if debug is disabled
    #define DEBUG_GPIO_SET(pin)
    #define DEBUG_GPIO_CLR(pin)
#endif

/**
 * @brief Initiate debug pins if any.
 *
 * @param None
 * @return 
 *
 */
esp_err_t init_debug_pins(void);

#endif
