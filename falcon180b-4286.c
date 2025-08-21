//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define MAX_THREADS 5

typedef struct {
    char message[100];
    time_t timestamp;
} Event;

typedef struct {
    int id;
    pthread_t thread;
} ThreadData;

Event events[MAX_EVENTS];
int eventCount = 0;
int lock = 0;

void logEvent(char* message) {
    lock = 1;
    eventCount++;
    if (eventCount >= MAX_EVENTS) {
        eventCount = 0;
    }
    strcpy(events[eventCount].message, message);
    time(&events[eventCount].timestamp);
    lock = 0;
}

void* threadFunction(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    int i = 0;
    while (1) {
        if (lock == 0) {
            lock = 1;
            if (eventCount > 0) {
                printf("Thread %d logging event: %s\n", data->id, events[i].message);
                lock = 0;
                i++;
                if (i >= eventCount) {
                    i = 0;
                }
            }
        }
        usleep(100000);
    }
    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    srand(time(NULL));
    for (i = 0; i < MAX_THREADS; i++) {
        ThreadData data;
        data.id = i + 1;
        pthread_create(&threads[i], NULL, threadFunction, (void*) &data);
    }

    while (1) {
        usleep(1000000);
        logEvent("Event logged by main thread");
    }

    return 0;
}