//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4

struct thread_data {
    int thread_id;
    int start_time;
    int end_time;
};

void *time_travel(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int thread_id = data->thread_id;
    int start_time = data->start_time;
    int end_time = data->end_time;

    printf("Thread %d is time traveling from %d to %d\n", thread_id, start_time, end_time);

    if (start_time > end_time) {
        printf("Thread %d is going back in time!\n", thread_id);
    } else {
        printf("Thread %d is going forward in time!\n", thread_id);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    int i;
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].start_time = rand() % 100;
        data[i].end_time = rand() % 100;

        printf("Thread %d is time traveling from %d to %d\n", data[i].thread_id, data[i].start_time, data[i].end_time);

        pthread_create(&threads[i], NULL, time_travel, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}