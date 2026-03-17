#include "driver/ledc.h"
#include "esp_log.h"
#include "pwm_engine.h"

static const char *TAG = "PWM_ENGINE";

esp_err_t pwm_engine_init(int gpio_num) {
    // Timer Configuration
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = PWM_MODE,
        .timer_num        = PWM_TIMER,
        .duty_resolution  = PWM_DUTY_RES,
        .freq_hz          = PWM_FREQUENCY,
        .clk_cfg          = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    // Channel Configuration
    ledc_channel_config_t ledc_channel = {
        .gpio_num       = gpio_num,
        .speed_mode     = PWM_MODE,
        .channel        = PWM_CHANNEL,
        .intr_type      = LEDC_INTR_DISABLE,
        .timer_sel      = PWM_TIMER,
        .duty           = 0, // Start at 0%
        .hpoint         = 0
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
    
    ESP_LOGI(TAG, "Initializing PWM on GPIO %d at %d Hz", gpio_num, PWM_FREQUENCY);
    return ledc_fade_func_install(0);
}

esp_err_t pwm_engine_set_duty(uint32_t duty) {
    if (duty > PWM_MAX_DUTY) { duty = PWM_MAX_DUTY; }

    esp_err_t ret = ledc_set_duty(PWM_MODE, PWM_CHANNEL, duty);
    if (ret == ESP_OK) {
        ret = ledc_update_duty(PWM_MODE, PWM_CHANNEL);
    }
    return ret;
}