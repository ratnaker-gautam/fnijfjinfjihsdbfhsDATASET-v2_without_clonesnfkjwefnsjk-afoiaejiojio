//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define EVENT_BUFFER_SIZE 1024

typedef struct {
    char message[EVENT_BUFFER_SIZE];
    time_t timestamp;
} Event;

pthread_mutex_t event_mutex = PTHREAD_MUTEX_INITIALIZER;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* message) {
    pthread_mutex_lock(&event_mutex);

    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer is full\n");
        pthread_mutex_unlock(&event_mutex);
        return;
    }

    strncpy(events[event_count].message, message, EVENT_BUFFER_SIZE - 1);
    events[event_count].message[EVENT_BUFFER_SIZE - 1] = '\0';
    events[event_count].timestamp = time(NULL);

    event_count++;

    pthread_mutex_unlock(&event_mutex);
}

void print_events() {
    pthread_mutex_lock(&event_mutex);

    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %ld\n", events[i].message, events[i].timestamp);
    }

    pthread_mutex_unlock(&event_mutex);
}

int main() {
    log_event("Program started");

    sleep(3);

    log_event("Some event happened");

    sleep(2);

    print_events();

    return 0;
}