//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_THREADS 10
#define MAX_EVENTS 100

typedef struct event {
    int type;
    int value;
} event_t;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int event_count = 0;
event_t events[MAX_EVENTS];

void add_event(int type, int value) {
    pthread_mutex_lock(&lock);
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full\n");
        pthread_mutex_unlock(&lock);
        return;
    }
    events[event_count] = (event_t) {type, value};
    event_count++;
    pthread_mutex_unlock(&lock);
    pthread_cond_signal(&cond);
}

void* monitor(void* arg) {
    int thread_id = *(int*) arg;
    printf("Thread %d started\n", thread_id);

    while (1) {
        pthread_mutex_lock(&lock);
        while (event_count == 0) {
            printf("Thread %d waiting for events\n", thread_id);
            pthread_cond_wait(&cond, &lock);
        }
        event_t event = events[--event_count];
        pthread_mutex_unlock(&lock);

        printf("Thread %d received event: type %d, value %d\n", thread_id, event.type, event.value);
        if (event.type == 1) {
            printf("Thread %d detected intrusion\n", thread_id);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS] = {0};

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, monitor, &thread_ids[i]);
    }

    while (1) {
        sleep(1);
        add_event(0, 0);
    }

    return 0;
}