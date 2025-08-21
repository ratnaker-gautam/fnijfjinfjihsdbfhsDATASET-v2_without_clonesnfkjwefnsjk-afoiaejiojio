//Falcon-180B DATASET v1.0 Category: System event logger ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_SIZE 512
#define MAX_EVENTS 100

// Event structure
typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Event logger
typedef struct {
    Event events[MAX_EVENTS];
    int current_event;
} EventLogger;

// Initialize event logger
void init_event_logger(EventLogger* logger) {
    logger->current_event = 0;
}

// Log an event
void log_event(EventLogger* logger, const char* message) {
    Event event;
    strncpy(event.message, message, MAX_EVENT_SIZE);
    event.timestamp = time(NULL);

    if (logger->current_event >= MAX_EVENTS) {
        logger->current_event = 0;
    }

    logger->events[logger->current_event++] = event;
}

// Print all events
void print_events(EventLogger* logger) {
    for (int i = 0; i < logger->current_event; i++) {
        printf("%s - %s\n", logger->events[i].message, ctime(&logger->events[i].timestamp));
    }
}

int main() {
    EventLogger logger;
    init_event_logger(&logger);

    log_event(&logger, "Program started");

    // Simulate some events
    for (int i = 0; i < 10; i++) {
        log_event(&logger, "Event #" + i);
        sleep(1);
    }

    print_events(&logger);

    return 0;
}