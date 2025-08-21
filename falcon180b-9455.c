//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_EVENTS 10
#define NUM_THREADS 3
#define MAX_TIME 100

struct event {
    int id;
    int time;
    int thread_id;
};

struct event events[NUM_EVENTS];
int num_events = 0;

void add_event(int id, int time, int thread_id) {
    events[num_events].id = id;
    events[num_events].time = time;
    events[num_events].thread_id = thread_id;
    num_events++;
}

void print_events() {
    printf("Events:\n");
    for (int i = 0; i < num_events; i++) {
        printf("ID: %d, Time: %d, Thread ID: %d\n", events[i].id, events[i].time, events[i].thread_id);
    }
}

void *thread_func(void *arg) {
    int thread_id = *((int *) arg);

    for (int i = 0; i < NUM_EVENTS; i++) {
        if (events[i].thread_id == thread_id) {
            sleep(events[i].time);
            printf("Thread %d executed event %d at time %d\n", thread_id, events[i].id, events[i].time);
        }
    }

    return NULL;
}

int main() {
    int thread_ids[NUM_THREADS];
    pthread_t threads[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_EVENTS; i++) {
        int id = rand() % 100;
        int time = rand() % MAX_TIME;
        int thread_id = rand() % NUM_THREADS;

        add_event(id, time, thread_id);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_events();

    return 0;
}