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
    
    // API Configuration
    document.getElementById('joke-api').value = config.apis?.jokeAPI || '';
    document.getElementById('quote-api').value = config.apis?.quoteAPI || '';
    document.getElementById('trivia-api').value = config.apis?.triviaAPI || '';
    document.getElementById('chatgpt-api-endpoint').value = config.apis?.chatgptApiEndpoint || '';
    document.getElementById('chatgpt-api-token').value = config.apis?.chatgptApiToken || '';
    
    // Validation Configuration (only maxCharacters)
    document.getElementById('max-characters').value = config.validation?.maxCharacters || 1000;
    
    // Unbidden Ink Configuration
    document.getElementById('unbidden-ink-enabled').checked = config.unbiddenInk?.enabled || false;
    document.getElementById('start-hour').value = config.unbiddenInk?.startHour || 10;
    document.getElementById('end-hour').value = config.unbiddenInk?.endHour || 16;
    document.getElementById('frequency-minutes').value = config.unbiddenInk?.frequencyMinutes || 60;
    document.getElementById('unbidden-ink-prompt').value = config.unbiddenInk?.prompt || '';
    
    // Button Configuration
    document.getElementById('button1-short').value = config.buttons?.button1?.shortAction || '/joke';
    document.getElementById('button1-long').value = config.buttons?.button1?.longAction || '';
    document.getElementById('button2-short').value = config.buttons?.button2?.shortAction || '/riddle';
    document.getElementById('button2-long').value = config.buttons?.button2?.longAction || '';
    document.getElementById('button3-short').value = config.buttons?.button3?.shortAction || '/quote';
    document.getElementById('button3-long').value = config.buttons?.button3?.longAction || '';
    document.getElementById('button4-short').value = config.buttons?.button4?.shortAction || '/quiz';
    document.getElementById('button4-long').value = config.buttons?.button4?.longAction || '';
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
        apis: {
            jokeAPI: document.getElementById('joke-api').value,
            quoteAPI: document.getElementById('quote-api').value,
            triviaAPI: document.getElementById('trivia-api').value,
            betterStackToken: currentConfig.apis?.betterStackToken || '',
            betterStackEndpoint: currentConfig.apis?.betterStackEndpoint || '',
            chatgptApiToken: document.getElementById('chatgpt-api-token').value,
            chatgptApiEndpoint: document.getElementById('chatgpt-api-endpoint').value
        },
        validation: {
            maxCharacters: parseInt(document.getElementById('max-characters').value)
        },
        unbiddenInk: {
            enabled: document.getElementById('unbidden-ink-enabled').checked,
            startHour: parseInt(document.getElementById('start-hour').value),
            endHour: parseInt(document.getElementById('end-hour').value),
            frequencyMinutes: parseInt(document.getElementById('frequency-minutes').value),
            prompt: document.getElementById('unbidden-ink-prompt').value
        },
        buttons: {
            button1: {
                shortAction: document.getElementById('button1-short').value,
                longAction: document.getElementById('button1-long').value
            },
            button2: {
                shortAction: document.getElementById('button2-short').value,
                longAction: document.getElementById('button2-long').value
            },
            button3: {
                shortAction: document.getElementById('button3-short').value,
                longAction: document.getElementById('button3-long').value
            },
            button4: {
                shortAction: document.getElementById('button4-short').value,
                longAction: document.getElementById('button4-long').value
            }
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