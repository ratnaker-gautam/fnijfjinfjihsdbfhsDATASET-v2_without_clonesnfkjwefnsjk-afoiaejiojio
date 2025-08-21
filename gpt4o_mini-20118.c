//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold the browser context
typedef struct {
    char currentURL[256];
    int isPluginActive;
    void (*showGreeting)(const char *);
} BrowserContext;

// Function to display greetings
void greetUser(const char *url) {
    printf("Welcome to the website: %s!\n", url);
    printf("Enjoy your browsing experience!\n");
}

// Function to activate the plugin
void activatePlugin(BrowserContext *browser) {
    browser->isPluginActive = 1;
    browser->showGreeting = greetUser;
    printf("Plugin activated!\n");
}

// Function to deactivate the plugin
void deactivatePlugin(BrowserContext *browser) {
    browser->isPluginActive = 0;
    browser->showGreeting = NULL;
    printf("Plugin deactivated!\n");
}

// Function to simulate browsing
void browse(BrowserContext *browser, const char *url) {
    strncpy(browser->currentURL, url, sizeof(browser->currentURL) - 1);
    browser->currentURL[sizeof(browser->currentURL) - 1] = '\0';
    
    printf("Browsing: %s\n", browser->currentURL);
    
    if (browser->isPluginActive && browser->showGreeting) {
        browser->showGreeting(browser->currentURL);
    }
}

// Main function to run the plugin
int main() {
    BrowserContext browser;
    memset(&browser, 0, sizeof(browser)); // Initialize the browser context

    // Activate the plugin
    activatePlugin(&browser);

    // Example browsing actions
    browse(&browser, "https://example.com");
    browse(&browser, "https://openai.com");
    browse(&browser, "https://github.com");

    // Deactivate the plugin
    deactivatePlugin(&browser);
    
    // Browsing without the plugin activated
    browse(&browser, "https://example.com");

    return 0;
}