/**
 * @file settings.js
 * @brief JavaScript for the settings page
 */

let currentConfig = {};

/**
 * Load configuration from server when page loads
 */
async function loadConfiguration() {
    try {
        const response = await fetch('/api/config');
        if (!response.ok) {
            throw new Error(`Failed to load configuration: ${response.status}`);
        }
        
        currentConfig = await response.json();
        populateForm(currentConfig);
        
        // Hide loading state and show form
        document.getElementById('loading-state').classList.add('hidden');
        document.getElementById('settings-form').classList.remove('hidden');
        
    } catch (error) {
        console.error('Error loading configuration:', error);
        showMessage('Failed to load configuration. Please refresh the page.', 'error');
    }
}

/**
 * Populate form fields with configuration data
 */
function populateForm(config) {
    // MQTT Configuration
    document.getElementById('mqtt-server').value = config.mqtt?.server || '';
    document.getElementById('mqtt-port').value = config.mqtt?.port || 8883;
    document.getElementById('mqtt-username').value = config.mqtt?.username || '';
    document.getElementById('mqtt-password').value = config.mqtt?.password || '';
    
    // Printer Configuration
    document.getElementById('heating-dots').value = config.printer?.heatingDots || 10;
    document.getElementById('heating-time').value = config.printer?.heatingTime || 150;
    document.getElementById('heating-interval').value = config.printer?.heatingInterval || 250;
    
    // API Configuration
    document.getElementById('joke-api').value = config.apis?.jokeAPI || '';
    document.getElementById('quote-api').value = config.apis?.quoteAPI || '';
    document.getElementById('trivia-api').value = config.apis?.triviaAPI || '';
    
    // Logging Configuration
    document.getElementById('log-level').value = config.logging?.level || 4;
    document.getElementById('serial-logging').checked = config.logging?.serialEnabled || false;
    document.getElementById('file-logging').checked = config.logging?.fileEnabled || false;
    document.getElementById('mqtt-logging').checked = config.logging?.mqttEnabled || false;
    document.getElementById('betterstack-logging').checked = config.logging?.betterStackEnabled || false;
    
    // Validation Configuration
    document.getElementById('max-characters').value = config.validation?.maxCharacters || 1000;
    document.getElementById('max-prompt-characters').value = config.validation?.maxPromptCharacters || 500;
    
    // Unbidden Ink Configuration
    document.getElementById('unbidden-ink-enabled').checked = config.unbiddenInk?.enabled || false;
    document.getElementById('start-hour').value = config.unbiddenInk?.startHour || 10;
    document.getElementById('end-hour').value = config.unbiddenInk?.endHour || 16;
    document.getElementById('frequency-minutes').value = config.unbiddenInk?.frequencyMinutes || 60;
    document.getElementById('unbidden-ink-prompt').value = config.unbiddenInk?.prompt || '';
}

/**
 * Collect form data and build configuration object
 */
function collectFormData() {
    return {
        mqtt: {
            server: document.getElementById('mqtt-server').value,
            port: parseInt(document.getElementById('mqtt-port').value),
            username: document.getElementById('mqtt-username').value,
            password: document.getElementById('mqtt-password').value
        },
        printer: {
            heatingDots: parseInt(document.getElementById('heating-dots').value),
            heatingTime: parseInt(document.getElementById('heating-time').value),
            heatingInterval: parseInt(document.getElementById('heating-interval').value)
        },
        apis: {
            jokeAPI: document.getElementById('joke-api').value,
            quoteAPI: document.getElementById('quote-api').value,
            triviaAPI: document.getElementById('trivia-api').value,
            betterStackToken: currentConfig.apis?.betterStackToken || '',
            betterStackEndpoint: currentConfig.apis?.betterStackEndpoint || '',
            unbiddenInkApiToken: currentConfig.apis?.unbiddenInkApiToken || '',
            unbiddenInkApiEndpoint: currentConfig.apis?.unbiddenInkApiEndpoint || ''
        },
        logging: {
            level: parseInt(document.getElementById('log-level').value),
            serialEnabled: document.getElementById('serial-logging').checked,
            fileEnabled: document.getElementById('file-logging').checked,
            mqttEnabled: document.getElementById('mqtt-logging').checked,
            betterStackEnabled: document.getElementById('betterstack-logging').checked,
            mqttLogTopic: currentConfig.logging?.mqttLogTopic || 'scribe/log',
            logFileName: currentConfig.logging?.logFileName || '/logs/scribe.log',
            maxLogFileSize: currentConfig.logging?.maxLogFileSize || 100000
        },
        rateLimiting: {
            minRequestInterval: currentConfig.rateLimiting?.minRequestInterval || 100,
            maxRequestsPerMinute: currentConfig.rateLimiting?.maxRequestsPerMinute || 60,
            rateLimitWindowMs: currentConfig.rateLimiting?.rateLimitWindowMs || 60000
        },
        validation: {
            maxCharacters: parseInt(document.getElementById('max-characters').value),
            maxPromptCharacters: parseInt(document.getElementById('max-prompt-characters').value),
            maxControlCharPercent: currentConfig.validation?.maxControlCharPercent || 10,
            maxJsonPayloadSize: currentConfig.validation?.maxJsonPayloadSize || 8192,
            minJokeLength: currentConfig.validation?.minJokeLength || 10
        },
        unbiddenInk: {
            enabled: document.getElementById('unbidden-ink-enabled').checked,
            startHour: parseInt(document.getElementById('start-hour').value),
            endHour: parseInt(document.getElementById('end-hour').value),
            frequencyMinutes: parseInt(document.getElementById('frequency-minutes').value),
            prompt: document.getElementById('unbidden-ink-prompt').value
        }
    };
}

/**
 * Save settings to server
 */
async function saveSettings(event) {
    event.preventDefault();
    
    // Show loading spinner
    document.getElementById('save-loading').classList.remove('hidden');
    
    try {
        const configData = collectFormData();
        
        const response = await fetch('/api/config', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify(configData)
        });
        
        const result = await response.json();
        
        if (response.ok && result.success) {
            showMessage('Settings saved successfully!', 'success');
            currentConfig = configData; // Update current config
        } else {
            throw new Error(result.error || 'Failed to save settings');
        }
        
    } catch (error) {
        console.error('Error saving settings:', error);
        showMessage(`Failed to save settings: ${error.message}`, 'error');
    } finally {
        // Hide loading spinner
        document.getElementById('save-loading').classList.add('hidden');
    }
}

/**
 * Show success or error message
 */
function showMessage(message, type) {
    const container = document.getElementById('message-container');
    
    const messageDiv = document.createElement('div');
    messageDiv.className = `p-4 rounded-lg shadow-lg mb-4 transition-all duration-300 ${
        type === 'success' 
            ? 'bg-green-100 text-green-800 border border-green-200' 
            : 'bg-red-100 text-red-800 border border-red-200'
    }`;
    
    messageDiv.innerHTML = `
        <div class="flex items-center space-x-2">
            <span class="text-xl">${type === 'success' ? '✅' : '❌'}</span>
            <span>${message}</span>
            <button onclick="this.parentElement.parentElement.remove()" class="ml-auto text-lg font-bold opacity-50 hover:opacity-100">×</button>
        </div>
    `;
    
    container.appendChild(messageDiv);
    
    // Auto-remove after 5 seconds
    setTimeout(() => {
        if (messageDiv.parentElement) {
            messageDiv.remove();
        }
    }, 5000);
}

/**
 * Go back to homepage
 */
function goBack() {
    window.location.href = '/';
}

/**
 * Initialize the page when DOM is loaded
 */
document.addEventListener('DOMContentLoaded', function() {
    loadConfiguration();
});