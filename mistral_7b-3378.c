//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define LOG_FILE "event.log"

// Custom event structure
typedef struct _Event {
    time_t timestamp;
    char description[100];
} Event;

// Function to write events to file
void LogEvent(const char* description) {
    FILE *fp;
    Event events[MAX_EVENTS];
    time_t now;

    // Open log file in append mode
    fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        printf("Failed to open log file!\n");
        exit(EXIT_FAILURE);
    }

    // Get current time
    time(&now);

    // Add event to buffer
    strcpy(events[MAX_EVENTS-1].description, description);
    events[MAX_EVENTS-1].timestamp = now;

    // If buffer is full, overwrite oldest event
    if (MAX_EVENTS == sizeof(events) / sizeof(Event)) {
        int i;
        for (i = 0; i < MAX_EVENTS-1; i++) {
            if (events[i].timestamp < events[MAX_EVENTS-1].timestamp) {
                events[i] = events[MAX_EVENTS-1];
                break;
            }
        }
    }

    // Write event to file
    fprintf(fp, "[%s] %s\n", ctime(&now), description);

    // Write event to buffer
    fprintf(stdout, "[%s] %s", ctime(&now), description);

    // Write event to screen and buffer
    printf("%s\n", description);

    // Write next event to file
    fwrite(&events[MAX_EVENTS-1], sizeof(Event), 1, fp);

    // Close log file
    fclose(fp);
}

// Main function
int main() {
    // Log some events
    LogEvent("Starting program...");
    LogEvent("Reading configuration file...");
    LogEvent("Connecting to database...");
    LogEvent("Database connection successful!");
    LogEvent("Initializing data structures...");
    LogEvent("Loading data from file...");
    LogEvent("Data loaded successfully!");
    LogEvent("Running data analysis...");
    LogEvent("Data analysis completed!");
    LogEvent("Generating report...");
    LogEvent("Report generated successfully!");
    LogEvent("Program terminating...");

    return EXIT_SUCCESS;
}