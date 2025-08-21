//Falcon-180B DATASET v1.0 Category: System event logger ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 512

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int num_events;
    int next_event_index;
    pthread_mutex_t lock;
} EventLogger;

EventLogger* event_logger_create() {
    EventLogger* logger = malloc(sizeof(EventLogger));
    if (logger == NULL) {
        printf("Error: Failed to create event logger\n");
        return NULL;
    }
    logger->num_events = 0;
    logger->next_event_index = 0;
    pthread_mutex_init(&logger->lock, NULL);
    return logger;
}

void event_logger_destroy(EventLogger* logger) {
    pthread_mutex_destroy(&logger->lock);
    free(logger);
}

void event_logger_log(EventLogger* logger, const char* event) {
    pthread_mutex_lock(&logger->lock);
    if (logger->num_events >= MAX_EVENTS) {
        printf("Error: Event logger is full\n");
        pthread_mutex_unlock(&logger->lock);
        return;
    }
    strncpy(logger->events[logger->num_events].event, event, MAX_EVENT_SIZE - 1);
    logger->events[logger->num_events].timestamp = time(NULL);
    logger->num_events++;
    pthread_mutex_unlock(&logger->lock);
}

void event_logger_print(EventLogger* logger) {
    pthread_mutex_lock(&logger->lock);
    printf("Event log:\n");
    for (int i = 0; i < logger->num_events; i++) {
        printf("%s - %s\n", logger->events[i].event, ctime(&logger->events[i].timestamp));
    }
    pthread_mutex_unlock(&logger->lock);
}

int main() {
    EventLogger* logger = event_logger_create();
    if (logger == NULL) {
        return 1;
    }
    event_logger_log(logger, "Program started");
    sleep(1);
    event_logger_log(logger, "First event logged");
    sleep(2);
    event_logger_log(logger, "Second event logged");
    event_logger_print(logger);
    event_logger_destroy(logger);
    return 0;
}