/**
 * @file test_runner.cpp
 * @brief Unified test runner for all test suites
 */

#include <unity.h>
#include <Arduino.h>

// Include all test headers - external function declarations
extern void run_basic_tests();
extern void run_character_mapping_tests();
extern void run_config_validation_tests();
extern void run_web_validation_tests();
extern void run_time_utils_tests();
extern void run_endpoint_integration_simple_tests();

void setUp(void)
{
    // Set up before each test
}

void tearDown(void)
{
    // Clean up after each test
}

void setup()
{
    delay(2000); // Wait for serial monitor

    UNITY_BEGIN();

    // Run all test suites
    Serial.println("=== Running Basic Framework Tests ===");
    run_basic_tests();

    Serial.println("=== Running Character Mapping Tests ===");
    run_character_mapping_tests();

    Serial.println("=== Running Config Validation Tests ===");
    run_config_validation_tests();

    Serial.println("=== Running Web Validation Tests ===");
    run_web_validation_tests();

    Serial.println("=== Running Time Utils Tests ===");
    run_time_utils_tests();

    Serial.println("=== Running Endpoint Integration Tests ===");
    run_endpoint_integration_simple_tests();

    UNITY_END();
}

void loop()
{
    // Unity handles everything in setup()
}
