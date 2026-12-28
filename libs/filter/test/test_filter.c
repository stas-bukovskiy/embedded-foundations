/* test_filter.c: unit tests for the filter module. */
#include "filter.h"
#include "unity.h"

#include <string.h>

static filter_t f;

void setUp(void)
{
    memset(&f, 0xFF, sizeof f);   /* garbage first, so filter_init() has to clean it */
    filter_init(&f);
}

void tearDown(void) {}

static void test_start_divides_by_real_count(void)
{
    TEST_ASSERT_EQUAL_UINT16(2000u, filter_update(&f, 2000u));
    TEST_ASSERT_EQUAL_UINT16(2050u, filter_update(&f, 2100u));
    TEST_ASSERT_EQUAL_UINT16(2000u, filter_update(&f, 1900u));
}

static void test_jump_needs_all_readings(void)
{
    static const uint16_t expected[FILTER_SIZE] = {
        1125u, 1250u, 1375u, 1500u, 1625u, 1750u, 1875u, 2000u};

    for (uint32_t i = 0u; i < FILTER_SIZE; i++) {
        filter_update(&f, 1000u);
    }
    for (uint32_t i = 0u; i < FILTER_SIZE; i++) {
        TEST_ASSERT_EQUAL_UINT16(expected[i], filter_update(&f, 2000u));
    }
}

static void test_spike_leaves_after_n_readings(void)
{
    for (uint32_t i = 0u; i < FILTER_SIZE; i++) {
        filter_update(&f, 2000u);
    }
    TEST_ASSERT_EQUAL_UINT16(2100u, filter_update(&f, 2800u));
    for (uint32_t i = 0u; i < FILTER_SIZE - 1u; i++) {
        TEST_ASSERT_EQUAL_UINT16(2100u, filter_update(&f, 2000u));
    }
    TEST_ASSERT_EQUAL_UINT16(2000u, filter_update(&f, 2000u));
}

static void test_long_run_at_adc_maximum(void)
{
    for (uint32_t i = 0u; i < 1000u; i++) {
        TEST_ASSERT_EQUAL_UINT16(4095u, filter_update(&f, 4095u));
    }
}

static void test_two_filters_do_not_mix(void)
{
    filter_t other;
    filter_init(&other);

    filter_update(&f, 1000u);
    filter_update(&other, 3000u);
    TEST_ASSERT_EQUAL_UINT16(1000u, filter_update(&f, 1000u));
    TEST_ASSERT_EQUAL_UINT16(3000u, filter_update(&other, 3000u));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_start_divides_by_real_count);
    RUN_TEST(test_jump_needs_all_readings);
    RUN_TEST(test_spike_leaves_after_n_readings);
    RUN_TEST(test_long_run_at_adc_maximum);
    RUN_TEST(test_two_filters_do_not_mix);
    return UNITY_END();
}
