/**
 * @file adc_dma.h
 * @author Abanoub Salah
 * @brief ADC Sampling Using DMA.
 * * This module handles ADC sampling using DMA buffers.
 */
#ifndef ADC_DMA_H
#define ADC_DMA_H
#include "freertos/queue.h"
#include "stdint.h"

// ESP32-S3 ADC1_CH0 is GPIO 1
#define ADC_UNIT                        (ADC_UNIT_1)
#define ADC_CHANNEL                     (ADC_CHANNEL_0)
#define ADC_SAMPLE_FREQUENCY            (5 * 1000)
#define ADC_READ_LEN                    (256)
#define ADC_FRAME_SIZE                  (ADC_READ_LEN * SOC_ADC_DIGI_RESULT_BYTES)
#define ADC_BUFFER_SIZE                 (20 * ADC_FRAME_SIZE)
#define ADC_CALIBRATION_MIN_VALUE       (0)
#define ADC_CALIBRATION_MAX_VALUE       (4095)
#define ADC_CALIBRATION_SAMPLING_MS     (4095)

/**
 * @brief Initializes and starts the Continuous DMA ADC.
 * * Configures ADC1 Channel 0 at 5kHz with a 256-sample frame size.
 * Uses the GDMA controller to stream data without CPU intervention.
 *
 * @param output_queue Pre-allocated Queue handle to receive ADC buffer pointers.
 * @return 
 * - ESP_OK: On success
 * - ESP_ERR_INVALID_STATE Driver state is invalid.
 * 
 */
esp_err_t pot_adc_dma_init(QueueHandle_t output_queue);

#endif
