//Falcon-180B DATASET v1.0 Category: System event logger ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 256

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int num_events;

void log_event(const char* event) {
    time_t now = time(NULL);
    strncpy(events[num_events].event, event, MAX_EVENT_SIZE);
    events[num_events].timestamp = now;
    num_events++;
    if (num_events == MAX_EVENTS) {
        num_events = 0;
    }
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

void* event_logger(void* arg) {
    while (1) {
        sleep(5);
        log_event("Periodic event");
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, event_logger, NULL);

    while (1) {
        char input[MAX_EVENT_SIZE];
        printf("Enter an event to log: ");
        fgets(input, MAX_EVENT_SIZE, stdin);
        log_event(input);
    }

    pthread_join(thread_id, NULL);
    print_events();

    return 0;
}