//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define PRIORITY_MAX 10
#define PRIORITY_MIN 1

struct thread_data {
    int thread_id;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void *runner(void *param) {
    struct thread_data *data = param;

    printf("Thread %d started with priority %d\n", data->thread_id, data->priority);
    sleep(data->burst_time);
    printf("Thread %d finished\n", data->thread_id);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];
    int i;
    int sum_waiting_time = 0;
    int sum_turnaround_time = 0;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].priority = rand() % (PRIORITY_MAX - PRIORITY_MIN + 1) + PRIORITY_MIN;
        data[i].burst_time = rand() % 10 + 1;

        printf("Thread %d created with priority %d and burst time %d\n", data[i].thread_id, data[i].priority, data[i].burst_time);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total waiting time: %d\n", sum_waiting_time);
    printf("Total turnaround time: %d\n", sum_turnaround_time);

    return 0;
}