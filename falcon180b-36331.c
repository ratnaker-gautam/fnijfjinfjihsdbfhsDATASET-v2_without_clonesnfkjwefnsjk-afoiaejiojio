//Falcon-180B DATASET v1.0 Category: System event logger ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define MAX_EVENTS 100
#define MAX_THREADS 10

typedef struct {
    char message[100];
    time_t timestamp;
    int thread_id;
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

void log_event(char *message, int thread_id) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer is full. Discarding event.\n");
        return;
    }

    strncpy(events[event_count].message, message, 99);
    events[event_count].timestamp = time(NULL);
    events[event_count].thread_id = thread_id;

    event_count++;
}

void print_events() {
    printf("=== Event Log ===\n");
    for (int i = 0; i < event_count; i++) {
        printf("[%d] %s - %s\n", events[i].thread_id, ctime(&events[i].timestamp), events[i].message);
    }
}

void *thread_function(void *arg) {
    char thread_name[20];
    sprintf(thread_name, "Thread %d", (int) arg);

    pthread_setname_np(pthread_self(), thread_name);

    for (int i = 0; i < 5; i++) {
        log_event("Hello from thread", (int) arg);
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *) i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_events();

    return 0;
}