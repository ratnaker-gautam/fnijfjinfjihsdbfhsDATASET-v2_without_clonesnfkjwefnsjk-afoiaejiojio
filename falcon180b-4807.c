//Falcon-180B DATASET v1.0 Category: System event logger ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_FILE_NAME 256
#define MAX_EVENTS 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

typedef struct {
    FILE *file;
    Event events[MAX_EVENTS];
    int num_events;
} EventLogger;

EventLogger *create_event_logger(const char *file_name) {
    EventLogger *logger = malloc(sizeof(EventLogger));
    if (logger == NULL) {
        printf("Error: Failed to allocate memory for event logger.\n");
        return NULL;
    }

    logger->file = fopen(file_name, "w");
    if (logger->file == NULL) {
        printf("Error: Failed to open event log file '%s'.\n", file_name);
        free(logger);
        return NULL;
    }

    logger->num_events = 0;
    return logger;
}

void destroy_event_logger(EventLogger *logger) {
    if (logger == NULL) {
        return;
    }

    fclose(logger->file);
    free(logger);
}

void log_event(EventLogger *logger, const char *event) {
    if (logger == NULL) {
        return;
    }

    if (logger->num_events >= MAX_EVENTS) {
        printf("Warning: Event log is full. Dropping event '%s'.\n", event);
        return;
    }

    strncpy(logger->events[logger->num_events].event, event, MAX_EVENT_SIZE);
    logger->events[logger->num_events].timestamp = time(NULL);
    logger->num_events++;

    fprintf(logger->file, "%s - %ld\n", logger->events[logger->num_events - 1].event, logger->events[logger->num_events - 1].timestamp);
    fflush(logger->file);
}

int main() {
    EventLogger *logger = create_event_logger("event_log.txt");

    if (logger == NULL) {
        return 1;
    }

    log_event(logger, "Program started");
    sleep(1);
    log_event(logger, "First event logged");
    sleep(2);
    log_event(logger, "Second event logged");

    destroy_event_logger(logger);

    return 0;
}