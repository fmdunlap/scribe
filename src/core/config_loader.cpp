/**
 * @file config_loader.cpp
 * @brief Implementation of dynamic configuration loader
 * @author Adam Knowles
 * @date 2025
 * @copyright Copyright (c) 2025 Adam Knowles. All rights reserved.
 * @license Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International
 */

#include "config_loader.h"
#include "config.h"
#include "logging.h"
#include <LittleFS.h>

// Global runtime configuration instance
static RuntimeConfig g_runtimeConfig;
static bool g_configLoaded = false;

bool loadRuntimeConfig() {
    File configFile = LittleFS.open("/config.json", "r");
    if (!configFile) {
        LOG_WARNING("CONFIG", "config.json not found, creating from defaults");
        if (createDefaultConfigFile()) {
            LOG_NOTICE("CONFIG", "Default config.json created, attempting to load");
            configFile = LittleFS.open("/config.json", "r");
            if (!configFile) {
                LOG_ERROR("CONFIG", "Failed to open newly created config.json");
                loadDefaultConfig();
                return false;
            }
        } else {
            LOG_ERROR("CONFIG", "Failed to create default config.json, using in-memory defaults");
            loadDefaultConfig();
            return false;
        }
    }
    
    DynamicJsonDocument doc(largeJsonDocumentSize);
    DeserializationError error = deserializeJson(doc, configFile);
    configFile.close();
    
    if (error) {
        LOG_ERROR("CONFIG", "Failed to parse config.json: %s, using defaults", error.c_str());
        loadDefaultConfig();
        return false;
    }
    
    // Load MQTT configuration
    JsonObject mqtt = doc["mqtt"];
    g_runtimeConfig.mqttServer = mqtt["server"] | mqttServer;
    g_runtimeConfig.mqttPort = mqtt["port"] | mqttPort;
    g_runtimeConfig.mqttUsername = mqtt["username"] | mqttUsername;
    g_runtimeConfig.mqttPassword = mqtt["password"] | mqttPassword;
    
    // Load printer configuration
    JsonObject printer = doc["printer"];
    g_runtimeConfig.heatingDots = printer["heatingDots"] | heatingDots;
    g_runtimeConfig.heatingTime = printer["heatingTime"] | heatingTime;
    g_runtimeConfig.heatingInterval = printer["heatingInterval"] | heatingInterval;
    
    // Load API configuration
    JsonObject apis = doc["apis"];
    g_runtimeConfig.jokeAPI = apis["jokeAPI"] | jokeAPI;
    g_runtimeConfig.quoteAPI = apis["quoteAPI"] | quoteAPI;
    g_runtimeConfig.triviaAPI = apis["triviaAPI"] | triviaAPI;
    g_runtimeConfig.betterStackToken = apis["betterStackToken"] | betterStackToken;
    g_runtimeConfig.betterStackEndpoint = apis["betterStackEndpoint"] | betterStackEndpoint;
    g_runtimeConfig.unbiddenInkApiToken = apis["unbiddenInkApiToken"] | unbiddenInkApiToken;
    g_runtimeConfig.unbiddenInkApiEndpoint = apis["unbiddenInkApiEndpoint"] | unbiddenInkApiEndpoint;
    
    // Load logging configuration
    JsonObject logging = doc["logging"];
    g_runtimeConfig.logLevel = logging["level"] | logLevel;
    g_runtimeConfig.serialEnabled = logging["serialEnabled"] | enableSerialLogging;
    g_runtimeConfig.fileEnabled = logging["fileEnabled"] | enableFileLogging;
    g_runtimeConfig.mqttEnabled = logging["mqttEnabled"] | enableMQTTLogging;
    g_runtimeConfig.betterStackEnabled = logging["betterStackEnabled"] | enableBetterStackLogging;
    g_runtimeConfig.mqttLogTopic = logging["mqttLogTopic"] | mqttLogTopic;
    g_runtimeConfig.logFileName = logging["logFileName"] | logFileName;
    g_runtimeConfig.maxLogFileSize = logging["maxLogFileSize"] | maxLogFileSize;
    
    // Load rate limiting configuration
    JsonObject rateLimiting = doc["rateLimiting"];
    g_runtimeConfig.minRequestInterval = rateLimiting["minRequestInterval"] | minRequestInterval;
    g_runtimeConfig.maxRequestsPerMinute = rateLimiting["maxRequestsPerMinute"] | maxRequestsPerMinute;
    g_runtimeConfig.rateLimitWindowMs = rateLimiting["rateLimitWindowMs"] | rateLimitWindowMs;
    
    // Load validation configuration
    JsonObject validation = doc["validation"];
    g_runtimeConfig.maxCharacters = validation["maxCharacters"] | maxCharacters;
    g_runtimeConfig.maxPromptCharacters = validation["maxPromptCharacters"] | maxPromptCharacters;
    g_runtimeConfig.maxControlCharPercent = validation["maxControlCharPercent"] | maxControlCharPercent;
    g_runtimeConfig.maxJsonPayloadSize = validation["maxJsonPayloadSize"] | maxJsonPayloadSize;
    g_runtimeConfig.minJokeLength = validation["minJokeLength"] | minJokeLength;
    
    // Load Unbidden Ink configuration
    JsonObject unbiddenInk = doc["unbiddenInk"];
    g_runtimeConfig.unbiddenInkEnabled = unbiddenInk["enabled"] | enableUnbiddenInk;
    g_runtimeConfig.unbiddenInkStartHour = unbiddenInk["startHour"] | unbiddenInkStartHour;
    g_runtimeConfig.unbiddenInkEndHour = unbiddenInk["endHour"] | unbiddenInkEndHour;
    g_runtimeConfig.unbiddenInkFrequencyMinutes = unbiddenInk["frequencyMinutes"] | unbiddenInkFrequencyMinutes;
    g_runtimeConfig.unbiddenInkPrompt = unbiddenInk["prompt"] | "Generate a short, encouraging motivational message to help me stay focused and positive. Keep it brief, uplifting, and practical.";
    
    g_configLoaded = true;
    LOG_NOTICE("CONFIG", "Configuration loaded from config.json successfully");
    return true;
}

void loadDefaultConfig() {
    // Load defaults from config.h constants
    g_runtimeConfig.mqttServer = mqttServer;
    g_runtimeConfig.mqttPort = mqttPort;
    g_runtimeConfig.mqttUsername = mqttUsername;
    g_runtimeConfig.mqttPassword = mqttPassword;
    
    g_runtimeConfig.heatingDots = heatingDots;
    g_runtimeConfig.heatingTime = heatingTime;
    g_runtimeConfig.heatingInterval = heatingInterval;
    
    g_runtimeConfig.jokeAPI = jokeAPI;
    g_runtimeConfig.quoteAPI = quoteAPI;
    g_runtimeConfig.triviaAPI = triviaAPI;
    g_runtimeConfig.betterStackToken = betterStackToken;
    g_runtimeConfig.betterStackEndpoint = betterStackEndpoint;
    g_runtimeConfig.unbiddenInkApiToken = unbiddenInkApiToken;
    g_runtimeConfig.unbiddenInkApiEndpoint = unbiddenInkApiEndpoint;
    
    g_runtimeConfig.logLevel = logLevel;
    g_runtimeConfig.serialEnabled = enableSerialLogging;
    g_runtimeConfig.fileEnabled = enableFileLogging;
    g_runtimeConfig.mqttEnabled = enableMQTTLogging;
    g_runtimeConfig.betterStackEnabled = enableBetterStackLogging;
    g_runtimeConfig.mqttLogTopic = mqttLogTopic;
    g_runtimeConfig.logFileName = logFileName;
    g_runtimeConfig.maxLogFileSize = maxLogFileSize;
    
    g_runtimeConfig.minRequestInterval = minRequestInterval;
    g_runtimeConfig.maxRequestsPerMinute = maxRequestsPerMinute;
    g_runtimeConfig.rateLimitWindowMs = rateLimitWindowMs;
    
    g_runtimeConfig.maxCharacters = maxCharacters;
    g_runtimeConfig.maxPromptCharacters = maxPromptCharacters;
    g_runtimeConfig.maxControlCharPercent = maxControlCharPercent;
    g_runtimeConfig.maxJsonPayloadSize = maxJsonPayloadSize;
    g_runtimeConfig.minJokeLength = minJokeLength;
    
    g_runtimeConfig.unbiddenInkEnabled = enableUnbiddenInk;
    g_runtimeConfig.unbiddenInkStartHour = unbiddenInkStartHour;
    g_runtimeConfig.unbiddenInkEndHour = unbiddenInkEndHour;
    g_runtimeConfig.unbiddenInkFrequencyMinutes = unbiddenInkFrequencyMinutes;
    g_runtimeConfig.unbiddenInkPrompt = "Generate a short, encouraging motivational message to help me stay focused and positive. Keep it brief, uplifting, and practical.";
    
    g_configLoaded = true;
    LOG_NOTICE("CONFIG", "Using default configuration from config.h");
}

const RuntimeConfig& getRuntimeConfig() {
    if (!g_configLoaded) {
        LOG_WARNING("CONFIG", "Configuration not loaded yet, using defaults");
        loadDefaultConfig();
    }
    return g_runtimeConfig;
}

bool initializeConfigSystem() {
    if (!LittleFS.begin()) {
        LOG_ERROR("CONFIG", "Failed to initialize LittleFS");
        return false;
    }
    
    return loadRuntimeConfig();
}

bool isConfigFileValid() {
    File configFile = LittleFS.open("/config.json", "r");
    if (!configFile) {
        return false;
    }
    
    DynamicJsonDocument doc(largeJsonDocumentSize);
    DeserializationError error = deserializeJson(doc, configFile);
    configFile.close();
    
    return error == DeserializationError::Ok;
}

bool createDefaultConfigFile() {
    File configFile = LittleFS.open("/config.json", "w");
    if (!configFile) {
        LOG_ERROR("CONFIG", "Failed to create config.json file");
        return false;
    }
    
    DynamicJsonDocument doc(largeJsonDocumentSize);
    
    // MQTT Configuration
    JsonObject mqtt = doc.createNestedObject("mqtt");
    mqtt["server"] = mqttServer;
    mqtt["port"] = mqttPort;
    mqtt["username"] = mqttUsername;
    mqtt["password"] = mqttPassword;
    
    // Printer Configuration
    JsonObject printer = doc.createNestedObject("printer");
    printer["heatingDots"] = heatingDots;
    printer["heatingTime"] = heatingTime;
    printer["heatingInterval"] = heatingInterval;
    
    // API Configuration
    JsonObject apis = doc.createNestedObject("apis");
    apis["jokeAPI"] = jokeAPI;
    apis["quoteAPI"] = quoteAPI;
    apis["triviaAPI"] = triviaAPI;
    apis["betterStackToken"] = betterStackToken;
    apis["betterStackEndpoint"] = betterStackEndpoint;
    apis["unbiddenInkApiToken"] = unbiddenInkApiToken;
    apis["unbiddenInkApiEndpoint"] = unbiddenInkApiEndpoint;
    
    // Logging Configuration
    JsonObject logging = doc.createNestedObject("logging");
    logging["level"] = logLevel;
    logging["serialEnabled"] = enableSerialLogging;
    logging["fileEnabled"] = enableFileLogging;
    logging["mqttEnabled"] = enableMQTTLogging;
    logging["betterStackEnabled"] = enableBetterStackLogging;
    logging["mqttLogTopic"] = mqttLogTopic;
    logging["logFileName"] = logFileName;
    logging["maxLogFileSize"] = maxLogFileSize;
    
    // Rate Limiting Configuration
    JsonObject rateLimiting = doc.createNestedObject("rateLimiting");
    rateLimiting["minRequestInterval"] = minRequestInterval;
    rateLimiting["maxRequestsPerMinute"] = maxRequestsPerMinute;
    rateLimiting["rateLimitWindowMs"] = rateLimitWindowMs;
    
    // Validation Configuration
    JsonObject validation = doc.createNestedObject("validation");
    validation["maxCharacters"] = maxCharacters;
    validation["maxPromptCharacters"] = maxPromptCharacters;
    validation["maxControlCharPercent"] = maxControlCharPercent;
    validation["maxJsonPayloadSize"] = maxJsonPayloadSize;
    validation["minJokeLength"] = minJokeLength;
    
    // Unbidden Ink Configuration
    JsonObject unbiddenInk = doc.createNestedObject("unbiddenInk");
    unbiddenInk["enabled"] = enableUnbiddenInk;
    unbiddenInk["startHour"] = unbiddenInkStartHour;
    unbiddenInk["endHour"] = unbiddenInkEndHour;
    unbiddenInk["frequencyMinutes"] = unbiddenInkFrequencyMinutes;
    unbiddenInk["prompt"] = "Generate a short, encouraging motivational message to help me stay focused and positive. Keep it brief, uplifting, and practical.";
    
    serializeJson(doc, configFile);
    configFile.close();
    
    LOG_NOTICE("CONFIG", "Created default config.json file from config.h constants");
    return true;
}