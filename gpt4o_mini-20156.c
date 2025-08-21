//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 2048
#define LOG_FILE "url_log.txt"

// Function to log the visited URL to a file
void log_url(const char *url) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "%s\n", url);
    fclose(file);
}

// Function to simulate URL capture from a browsing context
void capture_url(const char *url) {
    if (url == NULL || strlen(url) == 0) {
        fprintf(stderr, "Invalid URL.\n");
        return;
    }
    printf("Captured URL: %s\n", url);
    log_url(url);
}

// Function to simulate a browser environment and URL visits
void browser_simulation() {
    const char *urls[] = {
        "http://example.com",
        "http://openai.com",
        "http://github.com",
        "http://stackoverflow.com",
        "http://c.org"
    };

    printf("Simulating browser activity...\n");
    for (int i = 0; i < sizeof(urls) / sizeof(urls[0]); ++i) {
        capture_url(urls[i]);
    }
}

// Entry point of the plugin
int main() {
    printf("Starting URL logging browser plugin...\n");

    // Clear the log file at the beginning
    FILE *file = fopen(LOG_FILE, "w");
    if (file != NULL) {
        fclose(file);
    } else {
        perror("Unable to clear log file at start");
        return EXIT_FAILURE;
    }
    
    // Simulate browser activity
    browser_simulation();

    printf("Finished URL logging. Check %s for logged URLs.\n", LOG_FILE);
    return EXIT_SUCCESS;
}