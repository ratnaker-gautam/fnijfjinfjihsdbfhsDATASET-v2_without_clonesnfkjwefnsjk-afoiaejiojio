//Falcon-180B DATASET v1.0 Category: System event logger ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_EVENTS 1000

typedef struct {
    int id;
    char *description;
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void log_event(int id, char *description) {
    pthread_mutex_lock(&mutex);
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer is full!\n");
        pthread_mutex_unlock(&mutex);
        return;
    }
    Event e;
    e.id = id;
    e.description = description;
    e.timestamp = time(NULL);
    events[event_count++] = e;
    pthread_mutex_unlock(&mutex);
}

void display_events() {
    pthread_mutex_lock(&mutex);
    printf("ID\tDescription\tTimestamp\n");
    for (int i = 0; i < event_count; i++) {
        printf("%d\t%s\t%ld\n", events[i].id, events[i].description, events[i].timestamp);
    }
    pthread_mutex_unlock(&mutex);
}

void *event_logger(void *arg) {
    while (1) {
        sleep(1);
        log_event(rand() % 1000, "Random event");
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, event_logger, NULL);

    while (1) {
        display_events();
        sleep(5);
    }

    return 0;
}