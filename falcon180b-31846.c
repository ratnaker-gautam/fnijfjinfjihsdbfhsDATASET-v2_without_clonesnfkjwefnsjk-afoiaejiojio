//Falcon-180B DATASET v1.0 Category: System event logger ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define MAX_THREADS 10

typedef struct {
    char *event;
    time_t timestamp;
} Event;

typedef struct {
    int id;
    pthread_t thread;
} Thread;

Event events[MAX_EVENTS];
Thread threads[MAX_THREADS];
int next_event = 0;
int next_thread = 0;

void log_event(const char *event) {
    events[next_event].event = strdup(event);
    events[next_event].timestamp = time(NULL);
    next_event = (next_event + 1) % MAX_EVENTS;
}

void *thread_func(void *arg) {
    Thread *thread = arg;
    while (1) {
        sleep(1);
        int i;
        for (i = 0; i < MAX_EVENTS; i++) {
            if (events[i].timestamp > 0 && events[i].timestamp < time(NULL) - 60) {
                printf("Thread %d: Event '%s' occurred %ld seconds ago\n", thread->id, events[i].event, time(NULL) - events[i].timestamp);
            }
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_THREADS; i++) {
        threads[i].id = i + 1;
        pthread_create(&threads[i].thread, NULL, thread_func, &threads[i]);
    }
    while (1) {
        sleep(1);
        log_event("Random event");
    }
    return 0;
}