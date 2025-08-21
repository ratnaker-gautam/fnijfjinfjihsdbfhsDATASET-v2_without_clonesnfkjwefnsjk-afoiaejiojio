//Falcon-180B DATASET v1.0 Category: System event logger ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <errno.h>
#include <pthread.h>

#define MAX_EVENTS 1000
#define EVENT_BUFFER_SIZE 1024

typedef struct event_t {
    time_t timestamp;
    char message[EVENT_BUFFER_SIZE];
} event_t;

event_t event_buffer[MAX_EVENTS];
int event_count = 0;

pthread_mutex_t event_mutex = PTHREAD_MUTEX_INITIALIZER;

void log_event(const char* message) {
    pthread_mutex_lock(&event_mutex);

    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer full\n");
        pthread_mutex_unlock(&event_mutex);
        return;
    }

    event_t* event = &event_buffer[event_count++];
    event->timestamp = time(NULL);
    strncpy(event->message, message, EVENT_BUFFER_SIZE - 1);

    pthread_mutex_unlock(&event_mutex);
}

void dump_events() {
    pthread_mutex_lock(&event_mutex);

    for (int i = 0; i < event_count; ++i) {
        event_t* event = &event_buffer[i];
        printf("%.24s: %s\n", ctime(&event->timestamp), event->message);
    }

    pthread_mutex_unlock(&event_mutex);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; ++i) {
        int random_event = rand() % 3;

        switch(random_event) {
            case 0:
                log_event("INFO: System started");
                break;
            case 1:
                log_event("WARNING: Low disk space");
                break;
            case 2:
                log_event("ERROR: Database connection failed");
                break;
            default:
                break;
        }

        sleep(1);
    }

    dump_events();

    return 0;
}