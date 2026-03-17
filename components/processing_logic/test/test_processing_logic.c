#include "unity.h"
#include "processing_logic.h"

TEST_CASE("ADC to PWM Mapping is linear", "[processing]")
{
    // Test mid-point: (2048 * 8191) / 4095 = 4096.56 -> 4096
    TEST_ASSERT_EQUAL_UINT32(4096, calculate_pwm_duty(2048));
    
    // Test floor
    TEST_ASSERT_EQUAL_UINT32(0, calculate_pwm_duty(0));
    
    // Test ceiling: (4095 * 8191) / 4095 = 8191
    TEST_ASSERT_EQUAL_UINT32(8191, calculate_pwm_duty(4095));
}

TEST_CASE("Filter reduces jitter", "[processing]")
{
    //filter_reset();
    update_filter(4000);
    uint32_t first_output = get_filtered_val();
    
    // With alpha < 1.0, the first output should be less than the target
    TEST_ASSERT_TRUE(first_output < 4000);
    TEST_ASSERT_TRUE(first_output > 0);
}
