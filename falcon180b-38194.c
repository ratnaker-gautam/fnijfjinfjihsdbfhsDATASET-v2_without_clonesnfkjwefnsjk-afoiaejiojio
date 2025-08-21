//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 3
#define MAX_TIME 1000

struct thread_data {
    int id;
    int start_time;
    int end_time;
};

void *time_travel(void *arg) {
    struct thread_data *data = arg;
    int start_time = data->start_time;
    int end_time = data->end_time;

    printf("Thread %d traveling from %d to %d\n", data->id, start_time, end_time);

    for (int i = start_time; i < end_time; i++) {
        printf("Thread %d is now at time %d\n", data->id, i);
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start_time = rand() % MAX_TIME + 1;
        data[i].end_time = rand() % MAX_TIME + 1;

        if (data[i].start_time > data[i].end_time) {
            int temp = data[i].start_time;
            data[i].start_time = data[i].end_time;
            data[i].end_time = temp;
        }

        printf("Thread %d will travel from %d to %d\n", data[i].id, data[i].start_time, data[i].end_time);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, time_travel, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}