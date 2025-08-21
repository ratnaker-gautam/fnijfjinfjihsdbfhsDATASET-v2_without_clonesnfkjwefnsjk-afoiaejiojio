//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_EVENTS 100

typedef struct {
    char* event;
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int eventCount = 0;

void logEvent(char* event) {
    time_t timestamp = time(NULL);
    if (eventCount < MAX_EVENTS) {
        events[eventCount++] = (Event) {event, timestamp};
    } else {
        printf("Event buffer full!\n");
    }
}

void printEvents() {
    printf("Event log:\n");
    for (int i = 0; i < eventCount; i++) {
        printf("%s: %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

void* eventLoggerThread(void* arg) {
    char* event = (char*) arg;
    logEvent(event);
    return NULL;
}

int main() {
    pthread_t loggerThread;

    printf("Starting event logger...\n");
    pthread_create(&loggerThread, NULL, eventLoggerThread, "Logger started");

    sleep(1);

    logEvent("First event");
    logEvent("Second event");

    sleep(2);

    logEvent("Third event");

    pthread_join(loggerThread, NULL);

    printEvents();

    return 0;
}