//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 3

struct thread_data {
    int id;
    int start_year;
    int end_year;
};

void *time_travel(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int id = data->id;
    int start_year = data->start_year;
    int end_year = data->end_year;

    printf("Thread %d is traveling from %d to %d\n", id, start_year, end_year);
    for (int year = start_year; year <= end_year; year++) {
        printf("Thread %d is currently in the year %d\n", id, year);
        sleep(1);
    }
    printf("Thread %d has completed its time travel\n", id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    // Initialize thread data
    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start_year = 1900 + i * 10;
        data[i].end_year = 2100;
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, time_travel, &data[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}