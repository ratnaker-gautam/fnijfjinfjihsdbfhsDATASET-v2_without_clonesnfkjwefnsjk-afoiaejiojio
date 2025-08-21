//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PLUGIN_NAME "NatureCalm"
#define MAX_MESSAGE_LENGTH 256
#define MAX_URL_LENGTH 256

// Mock function to simulate a browser API for loading messages
void loadMessage(const char *message) {
    // In a real browser plugin, this function would integrate with browser APIs
    // Here we just print the message to the terminal
    printf("NatureCalm Plugin: %s\n", message);
}

// Function to check if the current URL matches peaceful sites
int checkPeacefulURL(const char *url) {
    const char *peacefulSites[] = {
        "www.nature.com",
        "www.calmingpictures.com",
        "www.peacefulmind.com",
        NULL // Null-terminate the array
    };

    for (int i = 0; peacefulSites[i] != NULL; i++) {
        if (strstr(url, peacefulSites[i]) != NULL) {
            return 1; // URL matches
        }
    }
    return 0; // URL does not match
}

// Function to generate a calming message
void generateCalmingMessage(char *message) {
    const char *messages[] = {
        "Take a deep breath and embrace the serenity.",
        "Nature's beauty is a gift that cultivates appreciation.",
        "Find peace in the whispers of the leaves.",
        "Allow yourself to be grounded by the earth.",
        "Breathe in tranquility; breathe out stress.",
        NULL // Null-terminate the array
    };

    int randomIndex = rand() % (sizeof(messages) / sizeof(messages[0]) - 1);
    strcpy(message, messages[randomIndex]);
}

// Main function that serves as the entry point of the plugin simulation
int main() {
    srand(time(NULL)); // Seed the random number generator
    char currentURL[MAX_URL_LENGTH] = "www.nature.com"; // Example URL
    char message[MAX_MESSAGE_LENGTH];

    printf("NatureCalm Plugin Started\n");

    // Simulate checking the URL
    if (checkPeacefulURL(currentURL)) {
        generateCalmingMessage(message);
        loadMessage(message); // Load the calming message in the browser
    } else {
        printf("No calming messages for this URL.\n");
    }

    printf("NatureCalm Plugin Ended\n");
    return 0;
}