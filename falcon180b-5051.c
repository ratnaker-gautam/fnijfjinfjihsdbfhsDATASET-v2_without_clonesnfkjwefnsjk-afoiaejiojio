//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Event structure
typedef struct {
    char* event_type;
    char* message;
    time_t timestamp;
} Event;

// Function prototypes
void log_event(Event* event);
void print_events(FILE* file);

int main() {
    Event event;
    char buffer[1024];
    char* message;
    time_t timestamp;

    // Initialize event logging
    event.event_type = "INIT";
    event.message = "Program started";
    timestamp = time(NULL);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&timestamp));
    strcat(buffer, " ");
    strcat(buffer, event.message);
    log_event(&event);

    // Example event logging
    event.event_type = "EXAMPLE";
    event.message = "This is an example event";
    timestamp = time(NULL);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&timestamp));
    strcat(buffer, " ");
    strcat(buffer, event.message);
    log_event(&event);

    // Print events to console
    print_events(stdout);

    return 0;
}

// Log an event to the event log
void log_event(Event* event) {
    FILE* event_log;
    event_log = fopen("event_log.txt", "a");

    if (event_log == NULL) {
        printf("Error: Could not open event log file.\n");
        return;
    }

    fprintf(event_log, "%s\n", event->message);
    fclose(event_log);
}

// Print events to a file
void print_events(FILE* file) {
    FILE* event_log;
    char buffer[1024];
    Event event;

    event_log = fopen("event_log.txt", "r");

    if (event_log == NULL) {
        printf("Error: Could not open event log file.\n");
        return;
    }

    while (fgets(buffer, sizeof(buffer), event_log)!= NULL) {
        printf("%s", buffer);
    }

    fclose(event_log);
}