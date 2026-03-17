#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "esp_adc/adc_continuous.h"
#include "esp_log.h"
#include "adc_dma.h"
#include "debug_pins.h"

static const char *TAG = "ADC_DMA";
static adc_continuous_handle_t adc_handle = NULL;

/**
 * @brief ISR Callback - It runs in interrupt context!.
 * * Configures ADC1 Channel 0 at 5kHz with a 256-sample frame size.
 * Uses the GDMA controller to stream data without CPU intervention.
 *
 * @param handle ADC handle
 * @param edata Pointer to event data buffer
 * @param user_data Queue handle to push data to
 * @return 
 * - true: a Task has woken with higher-priority and context-switch is needed
 * - false: No higher-priority task was woken
 */
static bool IRAM_ATTR adc_conv_done_cb(adc_continuous_handle_t handle, 
    const adc_continuous_evt_data_t *edata, 
    void *user_data) {
    DEBUG_GPIO_SET(DEBUG_PIN_ADC_INTERRUPT);
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    QueueHandle_t queue = (QueueHandle_t)user_data;

    // Send the raw data buffer address
    // We use the "FromISR" version of the FreeRTOS function
    xQueueSendFromISR(queue, &(edata->conv_frame_buffer), &xHigherPriorityTaskWoken);
    DEBUG_GPIO_CLR(DEBUG_PIN_ADC_INTERRUPT);

    // If true, FreeRTOS will yield to the consumer task immediately
    return xHigherPriorityTaskWoken;
}

esp_err_t pot_adc_dma_init(QueueHandle_t output_queue) {
    adc_continuous_handle_cfg_t adc_handle_config = {
        .max_store_buf_size = ADC_BUFFER_SIZE,
        .conv_frame_size = ADC_FRAME_SIZE,
    };

    adc_digi_pattern_config_t pattern_config = {
        .atten = ADC_ATTEN_DB_12,
        .channel = ADC_CHANNEL,
        .unit = ADC_UNIT,
        .bit_width = ADC_BITWIDTH_12,
    };

    adc_continuous_config_t adc_config = {
        .sample_freq_hz = ADC_SAMPLE_FREQUENCY,
        .conv_mode = ADC_CONV_SINGLE_UNIT_1,
        .format = ADC_DIGI_OUTPUT_FORMAT_TYPE2, // S3 specific format
        .pattern_num = 1,
        .adc_pattern = &pattern_config,
    };

    adc_continuous_evt_cbs_t cbs = {
        .on_conv_done = adc_conv_done_cb,
    };

    // Get a new handle
    ESP_ERROR_CHECK(adc_continuous_new_handle(&adc_handle_config, &adc_handle));

    // Configure ADC
    ESP_ERROR_CHECK(adc_continuous_config(adc_handle, &adc_config));

    // Register the callback
    adc_continuous_register_event_callbacks(adc_handle, &cbs, output_queue);
    ESP_LOGI(TAG, "Initialized ADC");

    return adc_continuous_start(adc_handle);
}

