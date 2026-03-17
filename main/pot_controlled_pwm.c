#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_adc/adc_continuous.h"
#include "esp_log.h"
#include "pot_controlled_pwm.h"
#include "adc_dma.h"
#include "processing_logic.h"
#include "pwm_engine.h"
#include "debug_pins.h"

static const char *TAG = "MAIN";
static QueueHandle_t adc_evt_queue;

static void pwm_control_task(void *pvParameters);

void app_main(void) {
    // Create Queue
    adc_evt_queue = xQueueCreate(20, sizeof(uint8_t *));

    // Initialize Debug Toggles first for profiling
    ESP_ERROR_CHECK(init_debug_pins());

    ESP_ERROR_CHECK(pwm_engine_init(PWM_PIN_NUM));

    // Pin PWM task to core1 leaving core0 for ISR and othe foreground tasks
    xTaskCreatePinnedToCore(pwm_control_task, "pwm_ctrl", 4096, NULL, 5, NULL, 1);

    ESP_ERROR_CHECK(pot_adc_dma_init(adc_evt_queue));
}

/**
 * @brief PWM control task.
 * * Blocks until queue is ready then process ADC frame,
 * updates filter from averaged readings,
 * calculated PWM duty cycle then sets it
 *
 * @param pvParameters Task parameters.
 * @return None.
 */
static void pwm_control_task(void *pvParameters) {
    uint8_t *frame_ptr = NULL;

    while (true) {
        // Block indefinitely until ISR sends the POINTER
        if (xQueueReceive(adc_evt_queue, &frame_ptr, portMAX_DELAY)) {
            DEBUG_GPIO_SET(DEBUG_PIN_PWM_TASK);

            if (frame_ptr != NULL) {
                // We use the fixed ADC_FRAME_SIZE since we only passed the pointer
                uint32_t avg_raw = process_frame(frame_ptr, ADC_FRAME_SIZE);

                update_filter(avg_raw);
                uint32_t duty = calculate_pwm_duty(get_filtered_val());

                pwm_engine_set_duty(duty);
            }

            DEBUG_GPIO_CLR(DEBUG_PIN_PWM_TASK);
        }
    }
}
