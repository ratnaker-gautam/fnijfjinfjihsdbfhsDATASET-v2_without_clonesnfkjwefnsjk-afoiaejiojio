//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 50

typedef struct {
    char name[EVENT_SIZE];
    char description[EVENT_SIZE];
    int priority;
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

pthread_mutex_t event_mutex = PTHREAD_MUTEX_INITIALIZER;

void add_event(event_t event) {
    pthread_mutex_lock(&event_mutex);
    if (event_count < MAX_EVENTS) {
        events[event_count] = event;
        event_count++;
    }
    pthread_mutex_unlock(&event_mutex);
}

void log_event(event_t event) {
    printf("Event: %s\nDescription: %s\nPriority: %d\n", event.name, event.description, event.priority);
}

void *event_logger(void *arg) {
    while (1) {
        pthread_mutex_lock(&event_mutex);
        if (event_count > 0) {
            log_event(events[--event_count]);
        }
        pthread_mutex_unlock(&event_mutex);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int i;

    for (i = 0; i < MAX_EVENTS; i++) {
        sprintf(events[i].name, "Event %d", i + 1);
        sprintf(events[i].description, "This is event %d", i + 1);
        events[i].priority = i + 1;
    }

    pthread_create(&thread_id, NULL, event_logger, NULL);

    while (1) {
        add_event(events[0]);
        sleep(2);
    }

    return 0;
}