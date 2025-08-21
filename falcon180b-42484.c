//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "event.log"

// Event structure
typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Function prototypes
void log_event(const char* message);
void print_events();

int main() {
    log_event("Starting program...");

    // Your program code goes here

    log_event("Exiting program...");
    print_events();

    return 0;
}

// Log an event to the event file
void log_event(const char* message) {
    FILE* event_file = fopen(EVENT_FILE, "a");
    if (event_file == NULL) {
        printf("Error: Could not open event file.\n");
        return;
    }

    Event event;
    strncpy(event.message, message, MAX_EVENT_SIZE);
    event.timestamp = time(NULL);

    fwrite(&event, sizeof(Event), 1, event_file);
    fclose(event_file);
}

// Print all events in the event file
void print_events() {
    FILE* event_file = fopen(EVENT_FILE, "r");
    if (event_file == NULL) {
        printf("No events found.\n");
        return;
    }

    Event event;
    while (fread(&event, sizeof(Event), 1, event_file) == 1) {
        printf("%s (%ld)\n", event.message, event.timestamp);
    }

    fclose(event_file);
}