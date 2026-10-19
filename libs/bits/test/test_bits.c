/* test_bits.c — unit tests for the bits module (like bits_test.go). */
#include "bits.h"
#include "unity.h"

void setUp(void) {}     /* runs before each test (required by Unity) */
void tearDown(void) {}  /* runs after each test */

static void test_set_turns_bit_on(void)
{
    TEST_ASSERT_EQUAL_HEX32(0x00000008u, bit_set(0u, 3));
    TEST_ASSERT_EQUAL_HEX32(0x80000000u, bit_set(0u, 31));
}

static void test_clear_turns_bit_off(void)
{
    TEST_ASSERT_EQUAL_HEX32(0xFFFFFFF7u, bit_clear(0xFFFFFFFFu, 3));
}

static void test_read_reports_state(void)
{
    TEST_ASSERT_TRUE(bit_read(0x10u, 4));
    TEST_ASSERT_FALSE(bit_read(0x10u, 5));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_set_turns_bit_on);
    RUN_TEST(test_clear_turns_bit_off);
    RUN_TEST(test_read_reports_state);
    return UNITY_END();
}
