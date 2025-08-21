//Falcon-180B DATASET v1.0 Category: System event logger ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024 // Maximum size of event message
#define MAX_EVENTS 100 // Maximum number of events to store

// Event structure
typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Event logger
typedef struct {
    Event events[MAX_EVENTS]; // Event array
    int num_events; // Number of events stored
} EventLogger;

// Initialize event logger
void event_logger_init(EventLogger* logger) {
    logger->num_events = 0;
}

// Log an event
void event_logger_log(EventLogger* logger, const char* message) {
    if (logger->num_events >= MAX_EVENTS) {
        printf("Error: Event log is full.\n");
        return;
    }

    strncpy(logger->events[logger->num_events].message, message, MAX_EVENT_SIZE);
    logger->events[logger->num_events].timestamp = time(NULL);
    logger->num_events++;
}

// Print event log
void event_logger_print(const EventLogger* logger) {
    printf("Event log:\n");
    for (int i = 0; i < logger->num_events; i++) {
        printf("%s - %s\n", ctime(&logger->events[i].timestamp), logger->events[i].message);
    }
}

int main() {
    EventLogger logger;
    event_logger_init(&logger);

    event_logger_log(&logger, "Program started");

    // Simulate some events
    for (int i = 0; i < 10; i++) {
        sprintf(logger.events[i].message, "Event %d", i);
        event_logger_log(&logger, logger.events[i].message);
        sleep(1); // Wait for 1 second
    }

    event_logger_print(&logger);

    return 0;
}