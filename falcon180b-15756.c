//Falcon-180B DATASET v1.0 Category: System event logger ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_EVENTS 100

struct event {
    int type;
    char *message;
    time_t timestamp;
};

int event_count = 0;
struct event events[MAX_EVENTS];

void log_event(int type, char *message) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer is full\n");
        return;
    }

    events[event_count].type = type;
    events[event_count].message = strdup(message);
    events[event_count].timestamp = time(NULL);

    event_count++;
}

void print_events() {
    for (int i = 0; i < event_count; i++) {
        printf("Type: %d\n", events[i].type);
        printf("Message: %s\n", events[i].message);
        printf("Timestamp: %s\n\n", ctime(&events[i].timestamp));
    }
}

void *event_logger(void *arg) {
    while (1) {
        sleep(1);

        log_event(1, "System event occurred");
    }

    return NULL;
}

int main() {
    pthread_t thread_id;

    pthread_create(&thread_id, NULL, event_logger, NULL);

    while (1) {
        sleep(5);

        log_event(2, "User event occurred");
    }

    return 0;
}