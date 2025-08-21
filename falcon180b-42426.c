//Falcon-180B DATASET v1.0 Category: System event logger ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_BUFFER_SIZE 1024

// Event structure
typedef struct {
    char* message;
    time_t timestamp;
} Event;

// Event logger structure
typedef struct {
    int event_count;
    Event events[MAX_EVENTS];
} EventLogger;

// Function prototypes
void init_event_logger(EventLogger* logger);
void log_event(EventLogger* logger, const char* message);
void print_event_log(const EventLogger* logger);

// Main function
int main() {
    EventLogger logger;
    init_event_logger(&logger);

    log_event(&logger, "Program started");

    // Simulate some events
    for (int i = 0; i < 10; i++) {
        sprintf(logger.events[i].message, "Event %d", i);
        log_event(&logger, logger.events[i].message);
        sleep(1);
    }

    print_event_log(&logger);

    return 0;
}

// Initialize the event logger
void init_event_logger(EventLogger* logger) {
    logger->event_count = 0;
    memset(logger->events, 0, sizeof(logger->events));
}

// Log an event
void log_event(EventLogger* logger, const char* message) {
    if (logger->event_count >= MAX_EVENTS) {
        printf("Event log is full. Cannot log event: %s\n", message);
        return;
    }

    time_t timestamp = time(NULL);
    strncpy(logger->events[logger->event_count].message, message, EVENT_BUFFER_SIZE);
    logger->events[logger->event_count].timestamp = timestamp;
    logger->event_count++;
}

// Print the event log
void print_event_log(const EventLogger* logger) {
    printf("=== Event Log ===\n");
    for (int i = 0; i < logger->event_count; i++) {
        printf("%s (%ld)\n", logger->events[i].message, logger->events[i].timestamp);
    }
}