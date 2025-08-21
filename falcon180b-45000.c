//Falcon-180B DATASET v1.0 Category: System event logger ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 64

typedef struct {
    char message[EVENT_SIZE];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void log_event(const char* msg) {
    if (num_events >= MAX_EVENTS) {
        printf("Event buffer full, dropping event: %s\n", msg);
        return;
    }

    strncpy(events[num_events].message, msg, EVENT_SIZE);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events() {
    printf("---------------------\n");
    printf("Event Log\n");
    printf("---------------------\n");

    for (int i = 0; i < num_events; i++) {
        printf("%s - %ld\n", events[i].message, events[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 50; i++) {
        char msg[EVENT_SIZE];
        sprintf(msg, "Event %d", i);
        log_event(msg);
    }

    print_events();

    return 0;
}