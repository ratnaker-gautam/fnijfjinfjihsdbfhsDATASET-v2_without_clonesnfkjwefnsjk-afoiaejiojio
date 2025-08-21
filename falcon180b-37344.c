//Falcon-180B DATASET v1.0 Category: System event logger ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define MAX_THREADS 10

typedef struct {
    char *message;
    time_t timestamp;
} Event;

typedef struct {
    int id;
    pthread_t thread;
} ThreadInfo;

Event events[MAX_EVENTS];
ThreadInfo threads[MAX_THREADS];
int next_event_index = 0;
int next_thread_index = 0;

void log_event(const char *message) {
    time_t now = time(NULL);
    strncpy(events[next_event_index].message, message, sizeof(events[0].message) - 1);
    events[next_event_index].timestamp = now;
    next_event_index = (next_event_index + 1) % MAX_EVENTS;
}

void *log_thread(void *arg) {
    ThreadInfo *info = arg;
    while (1) {
        pthread_mutex_lock(&info->id);
        if (next_event_index!= info->id) {
            pthread_mutex_unlock(&info->id);
            usleep(100000); // 100ms
        } else {
            pthread_mutex_unlock(&info->id);
            printf("%s (%ld)\n", events[info->id].message, events[info->id].timestamp);
        }
    }
    return NULL;
}

int main() {
    int i;
    for (i = 0; i < MAX_THREADS; i++) {
        threads[i].id = i;
        pthread_create(&threads[i].thread, NULL, log_thread, &threads[i]);
    }

    while (1) {
        log_event("Hello, world!");
        usleep(500000); // 500ms
    }

    return 0;
}