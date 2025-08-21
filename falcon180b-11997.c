//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define STACK_SIZE 1024
#define PRIORITY_MIN 1
#define PRIORITY_MAX 10

struct thread_data {
    int id;
    int priority;
    int quantum;
};

void *run_thread(void *arg) {
    struct thread_data *data = arg;
    int quantum = data->quantum;

    while (quantum > 0) {
        printf("Thread %d is running with priority %d\n", data->id, data->priority);
        sleep(1);
        quantum--;
    }

    pthread_exit(0);
}

int compare_priority(const void *a, const void *b) {
    struct thread_data *thread_a = (struct thread_data *) a;
    struct thread_data *thread_b = (struct thread_data *) b;

    if (thread_a->priority > thread_b->priority)
        return 1;
    else if (thread_a->priority < thread_b->priority)
        return -1;
    else
        return 0;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].priority = rand() % (PRIORITY_MAX - PRIORITY_MIN + 1) + PRIORITY_MIN;
        data[i].quantum = rand() % 10 + 1;
    }

    qsort(data, NUM_THREADS, sizeof(struct thread_data), compare_priority);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, run_thread, &data[i]);
        printf("Thread %d created with priority %d\n", data[i].id, data[i].priority);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}