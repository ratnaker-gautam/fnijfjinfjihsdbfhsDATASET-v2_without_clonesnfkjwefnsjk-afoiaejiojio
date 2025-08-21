//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Mock structure for Browser API
typedef struct {
    char title[256];
    void (*showAlert)(const char* message);
} BrowserAPI;

// Display an alert message in the browser
void alert(const char* message) {
    // This function would interact with the browser to show an alert
    // For demonstration, we'll just print to stdout
    printf("ALERT: %s\n", message);
}

// Initializes the plugin and registers the alert function
void init_plugin(BrowserAPI* api) {
    // Set up the mock Browser API
    strcpy(api->title, "Example Page Title");
    api->showAlert = alert;
}

// Function to create the plugin UI (in this example, just simulating a button press)
void create_ui(BrowserAPI* api) {
    // Simulate button "Click"
    printf("Button Clicked! Fetching the title...\n");
    char message[300];
    snprintf(message, sizeof(message), "Current Page Title: %s", api->title);
    
    // Call the alert function to display the current title
    api->showAlert(message);
}

// Main function to mimic plugin behavior
int main() {
    BrowserAPI api;
    
    // Initialize the plugin
    init_plugin(&api);

    // Create the UI which will handle the button click
    create_ui(&api);

    // Mock event loop; in a real plugin, this would be handled by the browser
    while (1) {
        // Simulating a simple waiting loop (like an event loop in a browser)
        sleep(1); // Sleep for 1 second
    }

    return 0;
}