//Falcon-180B DATASET v1.0 Category: System event logger ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100
#define MAX_FILE_NAME_LENGTH 100

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

typedef struct {
    FILE* file;
    Event events[MAX_EVENTS];
    int event_count;
} EventLogger;

void init_event_logger(EventLogger* logger, const char* file_name) {
    logger->file = fopen(file_name, "a");
    if (logger->file == NULL) {
        fprintf(stderr, "Error opening file %s\n", file_name);
        exit(EXIT_FAILURE);
    }
    logger->event_count = 0;
    memset(logger->events, 0, sizeof(logger->events));
}

void log_event(EventLogger* logger, const char* event) {
    if (logger->event_count == MAX_EVENTS) {
        fprintf(stderr, "Event logger is full\n");
        return;
    }
    strncpy(logger->events[logger->event_count].event, event, MAX_EVENT_LENGTH);
    logger->events[logger->event_count].timestamp = time(NULL);
    logger->event_count++;
    fprintf(logger->file, "%s - %s\n", ctime(&logger->events[logger->event_count-1].timestamp), logger->events[logger->event_count-1].event);
}

void close_event_logger(EventLogger* logger) {
    fclose(logger->file);
}

int main() {
    EventLogger logger;
    init_event_logger(&logger, "event_log.txt");
    log_event(&logger, "Program started");
    for (int i = 0; i < 10; i++) {
        char event[MAX_EVENT_LENGTH];
        sprintf(event, "Event %d", i+1);
        log_event(&logger, event);
        sleep(1);
    }
    close_event_logger(&logger);
    return 0;
}