//Falcon-180B DATASET v1.0 Category: System event logger ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define MAX_THREADS 10

typedef struct {
    char message[100];
    time_t timestamp;
} Event;

typedef struct {
    int id;
    pthread_t thread;
} ThreadData;

Event events[MAX_EVENTS];
ThreadData threads[MAX_THREADS];
int nextEventIndex = 0;
int nextThreadIndex = 0;

void logEvent(const char* message) {
    if (nextEventIndex >= MAX_EVENTS) {
        printf("Event buffer is full.\n");
        return;
    }

    strncpy(events[nextEventIndex].message, message, 100);
    events[nextEventIndex].timestamp = time(NULL);
    nextEventIndex++;
}

void* threadFunc(void* arg) {
    ThreadData* threadData = (ThreadData*) arg;
    int eventIndex = 0;

    while (1) {
        pthread_mutex_lock(&threadData->id);

        if (eventIndex >= nextEventIndex) {
            pthread_mutex_unlock(&threadData->id);
            break;
        }

        printf("Thread %d logged event: %s\n", threadData->id, events[eventIndex].message);
        eventIndex++;

        pthread_mutex_unlock(&threadData->id);
        usleep(100000);
    }

    return NULL;
}

int main() {
    int i;

    for (i = 0; i < MAX_THREADS; i++) {
        threads[i].id = i;
        pthread_create(&threads[i].thread, NULL, threadFunc, &threads[i]);
    }

    while (1) {
        logEvent("Hello, world!");
        usleep(100000);
    }

    return 0;
}