//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define STACK_SIZE 10000
#define PRIORITY_MAX 10
#define PRIORITY_MIN 1

struct thread_data {
    int id;
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void *runner(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i;

    for (i = 0; i < data->burst_time; i++) {
        printf("Thread %d is running...\n", data->id);
        fflush(stdout);
        sleep(1);
    }

    pthread_exit(NULL);
}

int compare_priority(const void *a, const void *b) {
    struct thread_data *data_a = (struct thread_data *) a;
    struct thread_data *data_b = (struct thread_data *) b;

    if (data_a->priority > data_b->priority) {
        return -1;
    } else if (data_a->priority < data_b->priority) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    struct thread_data threads_data[NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        threads_data[i].id = i + 1;
        threads_data[i].priority = rand() % (PRIORITY_MAX - PRIORITY_MIN + 1) + PRIORITY_MIN;
        threads_data[i].burst_time = rand() % 10 + 1;
    }

    qsort(threads_data, NUM_THREADS, sizeof(struct thread_data), compare_priority);

    for (i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d has priority %d\n", threads_data[i].id, threads_data[i].priority);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, (void *) &threads_data[i]);
        sleep(threads_data[i].burst_time);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}