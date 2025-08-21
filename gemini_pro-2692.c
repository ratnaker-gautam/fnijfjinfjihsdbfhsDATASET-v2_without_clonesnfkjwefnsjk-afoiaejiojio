//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <syslog.h>

#define MAX_EVENT_SIZE 1024

// Custom event structure
typedef struct {
    time_t timestamp;
    char *source;
    int level;
    char *message;
} Event;

// Initializes an event
void init_event(Event *event, time_t timestamp, char *source, int level, char *message) {
    event->timestamp = timestamp;
    event->source = strdup(source);
    event->level = level;
    event->message = strdup(message);
}

// Logs an event
void log_event(Event *event) {
    openlog("my_logger", LOG_PID, LOG_USER);
    syslog(event->level, "%s %s: %s", ctime(&event->timestamp), event->source, event->message);
    closelog();
}

// Frees the memory allocated for an event
void free_event(Event *event) {
    free(event->source);
    free(event->message);
}

int main() {
    // Create a new event
    Event event;
    init_event(&event, time(NULL), "my_program", LOG_INFO, "This is an informational message");

    // Log the event
    log_event(&event);

    // Free the memory allocated for the event
    free_event(&event);

    return 0;
}