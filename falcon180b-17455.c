//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 2
#define NUM_EVENTS 10

struct event {
    int time;
    int type;
};

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    int event_count = 0;

    while (event_count < NUM_EVENTS) {
        sleep(1);
        printf("Thread %d is waiting for an event...\n", thread_id);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS] = {1, 2};
    struct event events[NUM_EVENTS];

    srand(time(NULL));

    for (int i = 0; i < NUM_EVENTS; i++) {
        events[i].time = rand() % 10;
        events[i].type = rand() % 2;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_EVENTS; i++) {
        sleep(events[i].time);
        printf("Event %d occurred (type: %d)!\n", i + 1, events[i].type);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}