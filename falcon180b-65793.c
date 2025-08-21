//Falcon-180B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_LOG_SIZE 1000

typedef struct {
    char event[100];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENT_LOG_SIZE];
    int eventIndex;
} EventLogger;

void initializeEventLogger(EventLogger* logger) {
    logger->eventIndex = 0;
}

void logEvent(EventLogger* logger, const char* event) {
    Event newEvent;
    strncpy(newEvent.event, event, sizeof(newEvent.event) - 1);
    newEvent.timestamp = time(NULL);

    if (logger->eventIndex >= MAX_EVENT_LOG_SIZE) {
        logger->eventIndex = 0;
    }

    memcpy(&logger->events[logger->eventIndex], &newEvent, sizeof(Event));
    logger->eventIndex++;
}

void printEventLog(EventLogger* logger) {
    printf("Event Log:\n");
    for (int i = 0; i < logger->eventIndex; i++) {
        printf("%s - %s\n", logger->events[i].event, ctime(&logger->events[i].timestamp));
    }
}

int main() {
    EventLogger eventLogger;
    initializeEventLogger(&eventLogger);

    logEvent(&eventLogger, "Program started");
    sleep(1);

    logEvent(&eventLogger, "First event logged");
    sleep(2);

    logEvent(&eventLogger, "Second event logged");
    sleep(3);

    printEventLog(&eventLogger);

    return 0;
}