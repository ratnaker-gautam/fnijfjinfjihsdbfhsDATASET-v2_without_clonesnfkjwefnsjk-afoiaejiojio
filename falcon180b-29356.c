//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64

typedef struct {
    char event[EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void log_event(const char* event) {
    pthread_mutex_lock(&mutex);

    time_t now = time(NULL);
    strncpy(events[event_count].event, event, EVENT_SIZE);
    events[event_count].timestamp = now;

    printf("%s - %s\n", ctime(&now), event);

    event_count++;
    if (event_count >= MAX_EVENTS) {
        event_count = 0;
    }

    pthread_mutex_unlock(&mutex);
}

void* thread_func(void* arg) {
    while (1) {
        log_event("Thread event");
        sleep(1);
    }
}

int main() {
    pthread_t thread_id;

    pthread_create(&thread_id, NULL, thread_func, NULL);

    while (1) {
        log_event("Main event");
        sleep(2);
    }

    return 0;
}