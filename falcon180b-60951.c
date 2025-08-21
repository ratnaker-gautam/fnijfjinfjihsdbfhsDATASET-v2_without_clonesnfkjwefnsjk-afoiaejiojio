//Falcon-180B DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 1024

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

typedef struct {
    int num_events;
    Event events[MAX_EVENTS];
} EventLog;

static EventLog log = {0};
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void add_event(const char* event) {
    pthread_mutex_lock(&lock);
    time_t now = time(NULL);
    strncpy(log.events[log.num_events].event, event, MAX_EVENT_LENGTH);
    log.events[log.num_events].timestamp = now;
    log.num_events++;
    if (log.num_events >= MAX_EVENTS) {
        log.num_events = MAX_EVENTS - 1;
    }
    pthread_mutex_unlock(&lock);
}

void print_log() {
    pthread_mutex_lock(&lock);
    printf("Event log:\n");
    printf("------------------------\n");
    for (int i = 0; i < log.num_events; i++) {
        printf("%s - %s\n", ctime(&log.events[i].timestamp), log.events[i].event);
    }
    printf("------------------------\n");
    pthread_mutex_unlock(&lock);
}

int main() {
    add_event("Program started");
    sleep(1);
    add_event("First event");
    sleep(2);
    add_event("Second event");
    sleep(3);
    add_event("Third event");
    print_log();
    return 0;
}