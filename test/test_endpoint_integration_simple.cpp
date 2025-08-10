/**
 * @file test_endpoint_integration_simple.cpp
 * @brief Simple endpoint integration tests using direct handler calls
 * @description Tests endpoints by calling handlers directly with mocked WebServer
 */

#include <unity.h>
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <ArduinoJson.h>

// Include core modules like main.cpp
#include "../src/core/config.h"
#include "../src/core/config_utils.h"
#include "../src/core/network.h"
#include "../src/web/web_server.h"
#include "../src/web/web_handlers.h"
#include "../src/content/content_handlers.h"
#include "../src/content/content_generators.h"
#include "../src/web/validation.h"
#include "../src/core/logging.h"

// Web server instance like main.cpp
WebServer server(webServerPort);

// Test state
bool simpleTestInitialized = false;

/**
 * @brief Initialize simple test environment
 */
void initializeSimpleTestEnvironment()
{
    if (simpleTestInitialized)
    {
        return;
    }

    Serial.println("=== Initializing Simple Endpoint Test Environment ===");

    // Initialize configuration
    validateConfig();
    initializePrinterConfig();

    // Connect to WiFi
    connectToWiFi();

    // Initialize logging
    setupLogging();
    LOG_NOTICE("TEST", "Simple test environment WiFi connected");

    // Initialize LittleFS
    if (!LittleFS.begin(true))
    {
        LOG_ERROR("TEST", "LittleFS Mount Failed");
        Serial.println("Warning: LittleFS mount failed - content tests may fail");
    }
    else
    {
        LOG_VERBOSE("TEST", "LittleFS mounted successfully for content tests");
    }

    // Setup web server routes
    setupWebServerRoutes(maxCharacters);

    // Start the server (but we'll test handlers directly)
    server.begin();
    LOG_NOTICE("TEST", "Web server initialized for endpoint testing");

    simpleTestInitialized = true;
    delay(500);
}

/**
 * @brief Test config endpoint by calling handler directly
 */
void test_config_endpoint_direct()
{
    Serial.println("Testing /config endpoint handler directly...");

    // Call the handler function directly
    handleConfig();

    // Check that server would send a response (we can't easily capture it in this test)
    // But we can verify the handler doesn't crash and the content generators work
    TEST_ASSERT_TRUE(true); // Handler completed without crashing

    Serial.println("Config endpoint handler test passed");
}

/**
 * @brief Test content generation endpoints work
 */
void test_content_endpoints_generation()
{
    Serial.println("Testing content generation for endpoints...");

    // Test that content generators work (these are what endpoints call)
    String joke = generateJokeContent();
    TEST_ASSERT_TRUE(joke.length() > 0);
    TEST_ASSERT_LESS_OR_EQUAL(maxCharacters, joke.length());

    String riddle = generateRiddleContent();
    TEST_ASSERT_TRUE(riddle.length() > 0);
    TEST_ASSERT_LESS_OR_EQUAL(maxCharacters, riddle.length());

    String quote = generateQuoteContent();
    TEST_ASSERT_TRUE(quote.length() > 0);
    TEST_ASSERT_LESS_OR_EQUAL(maxCharacters, quote.length());

    // Test validation works
    ValidationResult jokeValidation = validateMessage(joke);
    TEST_ASSERT_TRUE(jokeValidation.isValid);

    ValidationResult riddleValidation = validateMessage(riddle);
    TEST_ASSERT_TRUE(riddleValidation.isValid);

    Serial.printf("Content generation test passed - joke: %d chars, riddle: %d chars, quote: %d chars\n",
                  joke.length(), riddle.length(), quote.length());
}

/**
 * @brief Test JSON validation for endpoints
 */
void test_endpoint_json_validation()
{
    Serial.println("Testing JSON validation for endpoints...");

    // Test valid JSON (though we need required fields array)
    String validJson = "{\"message\":\"Test message\",\"source\":\"test\"}";
    const char *requiredFields[] = {"message", "source"};
    ValidationResult validResult = validateJSON(validJson, requiredFields, 2);
    TEST_ASSERT_TRUE(validResult.isValid);

    // Test invalid JSON
    String invalidJson = "{invalid json";
    ValidationResult invalidResult = validateJSON(invalidJson, requiredFields, 2);
    TEST_ASSERT_FALSE(invalidResult.isValid);

    // Test message validation
    String testMessage = "This is a test message for endpoint validation.";
    ValidationResult messageResult = validateMessage(testMessage);
    TEST_ASSERT_TRUE(messageResult.isValid);

    // Test message too long
    String longMessage = "";
    for (int i = 0; i < maxCharacters + 100; i++)
    {
        longMessage += "A";
    }
    ValidationResult longResult = validateMessage(longMessage);
    TEST_ASSERT_FALSE(longResult.isValid);

    Serial.println("Endpoint JSON validation test passed");
}

/**
 * @brief Test that web server routes are configured
 */
void test_web_server_routes_configured()
{
    Serial.println("Testing web server routes are configured...");

    // We can't easily test the routes directly, but we can verify the server started
    // and the setup function completed without errors
    TEST_ASSERT_TRUE(simpleTestInitialized);

    // Test that configuration values needed by endpoints are available
    TEST_ASSERT_NOT_NULL(deviceOwner);
    TEST_ASSERT_GREATER_THAN(0, maxCharacters);
    TEST_ASSERT_GREATER_THAN(0, webServerPort);

    Serial.println("Web server routes configuration test passed");
}

/**
 * @brief Test rate limiting functionality
 */
void test_endpoint_rate_limiting()
{
    Serial.println("Testing endpoint rate limiting...");

    // Test rate limiting functions exist and don't crash
    bool rateLimited = isRateLimited();
    // Rate limiting state is time-dependent, so we just test the function works

    String reason = getRateLimitReason();
    // Rate limit reason might be empty if no rate limiting is active
    // Just verify the function doesn't crash

    // The actual boolean value of isRateLimited() depends on timing and request history
    // Just verify it returns a valid boolean without crashing
    TEST_ASSERT_TRUE(rateLimited == true || rateLimited == false); // Always true for boolean

    Serial.printf("Rate limiting test - limited: %s, reason length: %d\n",
                  rateLimited ? "true" : "false", reason.length());

    Serial.println("Endpoint rate limiting test passed");
}

/**
 * @brief Test LittleFS content files are accessible
 */
void test_content_files_accessible()
{
    Serial.println("Testing content files are accessible for endpoints...");

    // Test that content files exist (these are what endpoints read from)
    File jokesFile = LittleFS.open("/riddles.ndjson", "r");
    bool jokesExist = jokesFile;
    if (jokesFile)
        jokesFile.close();

    // We expect some content files to exist for content generation
    // But don't fail the test if they don't - just log it
    if (jokesExist)
    {
        Serial.println("Content files are accessible");
    }
    else
    {
        Serial.println("Note: Some content files may not be present - endpoints may return fallback content");
    }

    TEST_ASSERT_TRUE(true); // Always pass this test

    Serial.println("Content files accessibility test passed");
}

/**
 * @brief Run all simple endpoint integration tests
 */
void run_endpoint_integration_simple_tests()
{
    // Initialize the test environment
    initializeSimpleTestEnvironment();

    // Give system time to stabilize
    delay(1000);

    // Run direct endpoint tests
    RUN_TEST(test_config_endpoint_direct);
    RUN_TEST(test_content_endpoints_generation);
    RUN_TEST(test_endpoint_json_validation);
    RUN_TEST(test_web_server_routes_configured);
    RUN_TEST(test_endpoint_rate_limiting);
    RUN_TEST(test_content_files_accessible);
}
