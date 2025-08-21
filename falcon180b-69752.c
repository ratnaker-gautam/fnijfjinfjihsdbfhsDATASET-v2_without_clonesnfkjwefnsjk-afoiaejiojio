//Falcon-180B DATASET v1.0 Category: System event logger ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define MAX_EVENTS 100

typedef struct event {
    char *message;
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char *message) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer full\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    events[event_count].message = strdup(message);
    events[event_count].timestamp = now;

    event_count++;
}

void print_events() {
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", events[i].message, ctime(&events[i].timestamp));
    }
}

void *event_logger(void *arg) {
    while (1) {
        sleep(1);
        log_event("Event logged");
    }

    return NULL;
}

int main() {
    pthread_t thread;

    pthread_create(&thread, NULL, event_logger, NULL);

    while (1) {
        print_events();
        sleep(5);
    }

    return 0;
}