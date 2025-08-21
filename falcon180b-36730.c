//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10
#define PRIORITY_MAX 10
#define PRIORITY_MIN 1

struct thread_data {
    int id;
    int priority;
};

void *runner(void *arg) {
    struct thread_data *data = arg;
    int id = data->id;
    int priority = data->priority;

    printf("Thread %d started with priority %d\n", id, priority);

    // Simulate some work
    for (int i = 0; i < 1000000; i++) {
        int sum = 0;
        for (int j = 1; j <= 1000000; j++) {
            sum += j;
        }
    }

    printf("Thread %d finished with priority %d\n", id, priority);
    return NULL;
}

int compare_priorities(const void *a, const void *b) {
    struct thread_data *data_a = (struct thread_data *)a;
    struct thread_data *data_b = (struct thread_data *)b;

    if (data_a->priority > data_b->priority) {
        return 1;
    } else if (data_a->priority < data_b->priority) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].priority = rand() % (PRIORITY_MAX - PRIORITY_MIN + 1) + PRIORITY_MIN;
    }

    qsort(data, NUM_THREADS, sizeof(struct thread_data), compare_priorities);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}