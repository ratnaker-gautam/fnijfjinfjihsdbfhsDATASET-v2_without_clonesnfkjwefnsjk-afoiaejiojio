//Falcon-180B DATASET v1.0 Category: System event logger ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 1024
#define EVENT_FILE_NAME "event_log.txt"

// Struct to hold event information
typedef struct {
    char event_type[MAX_EVENT_LENGTH];
    char event_details[MAX_EVENT_LENGTH];
    time_t event_timestamp;
} Event;

// Function to log an event
void log_event(Event event) {
    FILE *event_file;
    event_file = fopen(EVENT_FILE_NAME, "a");

    if (event_file == NULL) {
        printf("Error opening event log file.\n");
        return;
    }

    fprintf(event_file, "Event Type: %s\nEvent Details: %s\nEvent Timestamp: %s", event.event_type, event.event_details, ctime(&event.event_timestamp));

    fclose(event_file);
}

// Function to get current timestamp
time_t get_timestamp() {
    time_t timestamp;
    time(&timestamp);
    return timestamp;
}

int main() {
    Event event;

    // Initialize event
    strcpy(event.event_type, "System Event");
    strcpy(event.event_details, "Program started");
    event.event_timestamp = get_timestamp();

    // Log event
    log_event(event);

    return 0;
}