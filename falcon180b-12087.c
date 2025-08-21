//Falcon-180B DATASET v1.0 Category: System event logger ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_BUFFER_SIZE 1024

// Struct to hold event data
typedef struct {
    char* message;
    time_t timestamp;
} Event;

int main() {
    // Initialize event buffer and event count
    Event events[MAX_EVENTS];
    int eventCount = 0;

    // Initialize logging
    FILE* logFile = fopen("event_log.txt", "w");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    // Main loop
    while (1) {
        // Check for new events
        if (eventCount >= MAX_EVENTS) {
            printf("Event buffer full. Discarding new events.\n");
            continue;
        }

        // Prompt user for input
        printf("Enter event message: ");
        char inputBuffer[EVENT_BUFFER_SIZE];
        fgets(inputBuffer, EVENT_BUFFER_SIZE, stdin);

        // Remove newline character from input
        inputBuffer[strcspn(inputBuffer, "\n")] = '\0';

        // Add event to buffer
        events[eventCount].message = strdup(inputBuffer);
        events[eventCount].timestamp = time(NULL);

        // Increment event count
        eventCount++;

        // Log event to file
        fprintf(logFile, "%s - %ld\n", events[eventCount - 1].message, events[eventCount - 1].timestamp);

        // Print event to console
        printf("%s - %ld\n", events[eventCount - 1].message, events[eventCount - 1].timestamp);
    }

    // Close log file
    fclose(logFile);

    return 0;
}