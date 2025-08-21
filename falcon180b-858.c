//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdarg.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int num_events;
} EventLogger;

void init_event_logger(EventLogger* logger) {
    logger->num_events = 0;
}

void log_event(EventLogger* logger, const char* format,...) {
    va_list args;
    Event event;

    va_start(args, format);
    vsnprintf(event.message, MAX_EVENT_SIZE, format, args);
    va_end(args);

    event.timestamp = time(NULL);

    if (logger->num_events >= MAX_EVENTS) {
        printf("Event logger is full. Discarding event.\n");
        return;
    }

    memcpy(&logger->events[logger->num_events], &event, sizeof(Event));
    logger->num_events++;
}

void print_events(EventLogger* logger) {
    for (int i = 0; i < logger->num_events; i++) {
        printf("%s (%ld)\n", logger->events[i].message, logger->events[i].timestamp);
    }
}

int main() {
    EventLogger logger;
    init_event_logger(&logger);

    log_event(&logger, "Program started");

    sleep(1);

    log_event(&logger, "First event logged after 1 second");

    sleep(2);

    log_event(&logger, "Second event logged after 2 seconds");

    sleep(1);

    log_event(&logger, "Third event logged after 3 seconds");

    print_events(&logger);

    return 0;
}