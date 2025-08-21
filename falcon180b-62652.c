//Falcon-180B DATASET v1.0 Category: System event logger ; Style: asynchronous
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<pthread.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct event_s {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int event_index = 0;

void log_event(char* message) {
    strncpy(events[event_index].message, message, MAX_EVENT_LENGTH);
    events[event_index].timestamp = time(NULL);
    event_index++;
    if(event_index == MAX_EVENTS) {
        event_index = 0;
    }
}

void* event_logger(void* arg) {
    while(1) {
        sleep(1);
        int i;
        for(i=0; i<MAX_EVENTS; i++) {
            if(events[i].timestamp!= 0) {
                printf("%s\n", events[i].message);
            }
        }
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, event_logger, NULL);

    while(1) {
        char input[MAX_EVENT_LENGTH];
        printf("Enter an event to log: ");
        fgets(input, MAX_EVENT_LENGTH, stdin);
        log_event(input);
    }

    return 0;
}