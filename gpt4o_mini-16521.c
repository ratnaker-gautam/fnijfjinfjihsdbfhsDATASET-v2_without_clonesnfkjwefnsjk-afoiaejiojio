//GPT-4o-mini DATASET v1.0 Category: Website Uptime Monitor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_URLS 5
#define CHECK_INTERVAL 5
#define URL_LENGTH 256

// This is our comical stormtrooper at the website galaxy checking URLs
void check_website(const char* url) {
    // Simulating our stormtrooper's quest to check the URL
    printf("⚔️ Stormtrooper is deploying to URL: %s\n", url);
    char command[URL_LENGTH + 10];
    snprintf(command, sizeof(command), "curl -s -o /dev/null -w \"%%{http_code}\" %s", url);
    
    // Execute command and get return code
    int status = system(command);
    if (status == 0) {
        printf("👮‍♂️ The website %s is alive and well! 🎉\n", url);
    } else {
        printf("💀 Oh no! The website %s is down! SOS! 📉\n", url);
    }
}

int main() {
    const char* urls[MAX_URLS] = {
        "http://example.com",
        "http://example.org",
        "http://example.net",
        "http://funnyurl.com",
        "http://iamdownrightnow.com"
    };

    printf("🏰 Welcome to Website Uptime Monitor! 🌐\n");
    printf("🎤 Let's check if these valiant URLs are alive... 🎤\n");

    while (1) {
        for (int i = 0; i < MAX_URLS; i++) {
            // Check each URL in our quirky list
            check_website(urls[i]);
        }
        // Sleep for a bit so our stormtrooper doesn’t get fatigued
        printf("⏳ Checking again in %d seconds...\n", CHECK_INTERVAL);
        sleep(CHECK_INTERVAL);
    }
    
    return 0;
}