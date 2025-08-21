//Falcon-180B DATASET v1.0 Category: System event logger ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024

// Event structure
typedef struct {
    char event_type[32];
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Function prototypes
void log_event(const char *event_type, const char *message);
void print_events(FILE *file);

// Global variables
Event events[100]; // Maximum number of events
int num_events = 0; // Number of events logged

// Log an event
void log_event(const char *event_type, const char *message) {
    if (num_events >= 100) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    strncpy(events[num_events].event_type, event_type, 32);
    strncpy(events[num_events].message, message, MAX_EVENT_SIZE);
    events[num_events].timestamp = time(NULL);

    num_events++;
}

// Print events to file
void print_events(FILE *file) {
    fprintf(file, "Event Type\tMessage\tTimestamp\n");
    for (int i = 0; i < num_events; i++) {
        fprintf(file, "%-32s%-200s%s\n", events[i].event_type, events[i].message, ctime(&events[i].timestamp));
    }
}

int main() {
    log_event("INFO", "Program started");
    log_event("WARNING", "Low disk space");
    log_event("ERROR", "File not found");

    FILE *log_file = fopen("event_log.txt", "w");
    if (log_file == NULL) {
        printf("Error: Could not create log file.\n");
        return 1;
    }

    print_events(log_file);
    fclose(log_file);

    return 0;
}