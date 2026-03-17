#include "esp_log.h"
#include "debug_pins.h"

esp_err_t init_debug_pins(void) {
#ifdef CONFIG_ENABLE_DEBUG_PINS
    // Configuration structure
    gpio_config_t io_conf = {
        // Bit mask for all pins to configure as outputs
        .pin_bit_mask = (1ULL << DEBUG_PIN_ADC_INTERRUPT) | (1ULL << DEBUG_PIN_PWM_TASK),
        // Set as output mode
        .mode = GPIO_MODE_OUTPUT,
        // Disable internal pull-ups/downs for high-speed toggling
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        // Disable interrupts on these pins
        .intr_type = GPIO_INTR_DISABLE,
    };

    // Apply configuration
    esp_err_t err = gpio_config(&io_conf);
    
    if (err != ESP_OK) {
        ESP_LOGE("DEBUG", "Failed to configure GPIOs: %s", esp_err_to_name(err));
    } else {
        // Ensure pins start at Logic LOW
        gpio_set_level(DEBUG_PIN_ADC_INTERRUPT, 0);
        gpio_set_level(DEBUG_PIN_PWM_TASK, 0);
    }

    return err;
#endif
    return ESP_OK;
}
