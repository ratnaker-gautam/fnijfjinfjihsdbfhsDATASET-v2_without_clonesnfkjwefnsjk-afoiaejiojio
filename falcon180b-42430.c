//Falcon-180B DATASET v1.0 Category: System event logger ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 100
#define MAX_EVENTS 1000
#define EVENT_FILE "events.log"

// Struct to hold event data
typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

// Function to log an event
void log_event(char* message) {
    FILE* file;
    Event event;

    // Open the event file for appending
    file = fopen(EVENT_FILE, "a");
    if (file == NULL) {
        printf("Error opening event file.\n");
        return;
    }

    // Get the current time
    time(&event.timestamp);

    // Copy the message into the event struct
    strncpy(event.message, message, MAX_EVENT_LENGTH);

    // Write the event to the file
    fwrite(&event, sizeof(Event), 1, file);

    // Close the file
    fclose(file);
}

int main() {
    int i;

    // Initialize random seed
    srand(time(NULL));

    // Loop to generate random events
    for (i = 0; i < MAX_EVENTS; i++) {
        // Generate a random message
        char message[MAX_EVENT_LENGTH];
        sprintf(message, "Event %d: %s", i, "Random message");

        // Log the event
        log_event(message);

        // Sleep for a random amount of time
        int sleep_time = rand() % 5;
        sleep(sleep_time);
    }

    return 0;
}