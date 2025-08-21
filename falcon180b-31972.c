//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 5
#define STACK_SIZE 1024

struct thread_data {
    int id;
    int priority;
    int burst_time;
    int wait_time;
    int turnaround_time;
};

void *runner(void *param) {
    struct thread_data *data = (struct thread_data *) param;
    int i;

    for (i = 0; i < data->burst_time; i++) {
        printf("Thread %d is running...\n", data->id);
        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];
    int i, j, sum_wait_time = 0, sum_turnaround_time = 0;
    int quantum = 2;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].priority = rand() % 10;
        data[i].burst_time = rand() % 10 + 1;
        data[i].wait_time = 0;
        data[i].turnaround_time = 0;
    }

    printf("CPU Scheduling Algorithms Example Program\n");
    printf("Number of Threads: %d\n", NUM_THREADS);
    printf("Quantum: %d\n", quantum);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
        printf("Thread %d created.\n", data[i].id);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Thread %d finished.\n", data[i].id);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        sum_wait_time += data[i].wait_time;
        sum_turnaround_time += data[i].turnaround_time;
    }

    printf("Average Wait Time: %.2f\n", (float) sum_wait_time / NUM_THREADS);
    printf("Average Turnaround Time: %.2f\n", (float) sum_turnaround_time / NUM_THREADS);

    return 0;
}