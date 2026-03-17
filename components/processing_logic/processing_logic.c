#include <stdint.h>
#include "esp_adc/adc_continuous.h"
#include "processing_logic.h"

static uint32_t filtered_val = 0;
static uint32_t calib_min = 0;
static uint32_t calib_max = 4095;

uint32_t process_frame(uint8_t *buffer, uint32_t length) {
    uint32_t sum = 0;
    uint32_t count = 0;

    for (int i = 0; i < length; i += SOC_ADC_DIGI_RESULT_BYTES) {
        adc_digi_output_data_t *p = (adc_digi_output_data_t *)&buffer[i];
        /* The S3 uses Type 2 format. We extract the 12-bit data field. */
        sum += p->type2.data;
        ++count;
    }

    return (count > 0) ? (sum / count) : 0;
}

uint32_t calculate_pwm_duty(uint32_t adc_raw) {
    // Safety Check: Avoid division by zero
    if (calib_max <= calib_min) {
        return 0; // 0 as default
    }

    // Clamp to observed range
    if (adc_raw < calib_min) { adc_raw = calib_min; }
    if (adc_raw > calib_max) { adc_raw = calib_max; }

    // Linear mapping of 12-bits ADC to 13-bits PWM
    uint64_t numerator = (uint64_t)(adc_raw - calib_min) * 8191;
    uint32_t divisor = (calib_max - calib_min);

    // Adding (divisor / 2) for rounding
    return (uint32_t)((numerator + (divisor / 2)) / divisor);
}

void update_filter(uint32_t new_sample) {
    // If it's the first sample, initialize the filter
    if (filtered_val == 0) {
        filtered_val = (new_sample << FILTER_SHIFT);
        return ;
    }

    // Formula: (Alpha * New) + ((1 - Alpha) * Old)
    // We do everything pre-scaled by FILTER_SCALE
    uint32_t new_part = (new_sample * ALPHA);
    uint32_t old_part = ((filtered_val * (FILTER_SCALE - ALPHA)) >> FILTER_SHIFT);

    filtered_val = (new_part + old_part);
}

uint32_t get_filtered_val(void) {
    return (filtered_val >> FILTER_SHIFT);
}