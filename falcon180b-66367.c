//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define STACK_SIZE 1024

struct thread_data {
    int id;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void *runner(void *param) {
    struct thread_data *data = (struct thread_data *) param;
    int i;

    for (i = 0; i < data->burst_time; i++) {
        printf("Thread %d is running...\n", data->id);
        fflush(stdout);
        sleep(1);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];
    int i, j, sum_wt = 0, sum_tt = 0;
    int min_bt = 999;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].priority = rand() % 10 + 1;
        data[i].burst_time = rand() % 20 + 1;

        if (data[i].burst_time < min_bt)
            min_bt = data[i].burst_time;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].waiting_time = 0;
        data[i].turnaround_time = 0;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, (void *) &data[i]);
        printf("Thread %d created...\n", data[i].id);
        fflush(stdout);
        sleep(1);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        sum_wt += data[i].waiting_time;
        sum_tt += data[i].turnaround_time;
    }

    printf("Average waiting time: %.2f\n", (float) sum_wt / NUM_THREADS);
    printf("Average turnaround time: %.2f\n", (float) sum_tt / NUM_THREADS);

    return 0;
}