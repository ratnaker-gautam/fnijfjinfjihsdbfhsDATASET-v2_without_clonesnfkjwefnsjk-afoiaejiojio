//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ultraprecise
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<pthread.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* event) {
    time_t now = time(NULL);
    strncpy(events[event_count].event, event, MAX_EVENT_SIZE);
    events[event_count].timestamp = now;
    event_count++;
    event_count %= MAX_EVENTS;
}

void print_events() {
    for(int i=0; i<MAX_EVENTS; i++) {
        if(events[i].timestamp!= 0) {
            printf("[%ld] %s\n", events[i].timestamp, events[i].event);
        }
    }
}

void* event_logger(void* arg) {
    while(1) {
        sleep(1);
        log_event("Logger event");
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int ret;

    ret = pthread_create(&thread_id, NULL, event_logger, NULL);
    if(ret!= 0) {
        printf("Error: unable to create thread, %d\n", ret);
        exit(-1);
    }

    while(1) {
        print_events();
        sleep(5);
    }

    return 0;
}