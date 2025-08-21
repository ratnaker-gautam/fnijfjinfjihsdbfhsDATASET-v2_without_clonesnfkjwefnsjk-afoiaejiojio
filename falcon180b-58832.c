//Falcon-180B DATASET v1.0 Category: System event logger ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 256

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* event) {
    if (event_count >= MAX_EVENTS) {
        printf("Event log is full.\n");
        return;
    }
    strncpy(events[event_count].event, event, MAX_EVENT_LENGTH);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_event_log() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

void* event_logger(void* arg) {
    while (1) {
        sleep(1);
        log_event("Heartbeat");
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, event_logger, NULL);

    while (1) {
        char input[MAX_EVENT_LENGTH];
        printf("Enter an event to log: ");
        fgets(input, MAX_EVENT_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        log_event(input);
    }

    pthread_join(thread_id, NULL);
    print_event_log();

    return 0;
}