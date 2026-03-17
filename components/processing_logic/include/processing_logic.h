/**
 * @file processing_logic.h
 * @author Abanoub Salah
 * @brief DSP and signal conditioning for pot-controlled PWM.
 * * This module handles DMA buffer parsing and fixed-point 
 * filtering for high-speed industrial control.
 */
#ifndef PROCESSING_LOGIC_H
#define PROCESSING_LOGIC_H

#define FILTER_SHIFT (10)                // 10-bits
#define FILTER_SCALE (1 << FILTER_SHIFT) // 1024
#define ALPHA        (102)               // Roughly 0.1 * 1024

/**
 * @brief Calculates the average raw value from a DMA buffer.
 * * Iterates through a Type-2 ADC frame and extracts 12-bit samples.
 *
 * @param buffer Pointer to the raw DMA memory chunk.
 * @param length Size of the buffer in bytes.
 * @return The arithmetic mean of all samples in the frame (0-4095).
 */
uint32_t process_frame(uint8_t *buffer, uint32_t length);

/**
 * @brief Maps a raw ADC value to a 13-bit PWM duty cycle.
 * * Uses 64-bit intermediate math to maintain precision during scaling.
 * Clamps output between 0 and 8191 based on calib_min/max.
 *
 * @param adc_raw The filtered/averaged ADC reading.
 * @return uint32_t The corresponding PWM duty (0 to 8191).
 */
uint32_t calculate_pwm_duty(uint32_t adc_raw);

/**
 * @brief Updates filtered value.
 * * Uses fixed-point arithmatic with formula:
 * (a * old_value + (1 - a) * new_sample)
 * to calculate updated value
 *
 * @param new_sample The averaged raw value.
 * @return None
 */
void update_filter(uint32_t new_sample);

/**
 * @brief Gets filtered value.
 *
 * @param None.
 * @return uint32_t Filtered value
 */

uint32_t get_filtered_val(void);

#endif