//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_VALUE 1000

int values[MAX_THREADS][MAX_VALUE];
int thread_count = 0;

void *generate_fibonacci(void *arg) {
    int thread_id = *(int *) arg;
    int i, j, k;

    for (i = 0; i < MAX_VALUE; i++) {
        values[thread_id][i] = 0;
    }

    for (i = 0; i < 2; i++) {
        values[thread_id][i] = i;
    }

    for (i = 2; i < MAX_VALUE; i++) {
        values[thread_id][i] = values[thread_id][i - 1] + values[thread_id][i - 2];
    }

    pthread_exit(NULL);
}

void create_threads() {
    int i;
    pthread_t threads[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_fibonacci, (void *) &i);
        thread_count++;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
}

void print_fibonacci(int thread_id) {
    int i;

    for (i = 0; i < MAX_VALUE; i++) {
        printf("%d ", values[thread_id][i]);
    }

    printf("\n");
}

int main() {
    int i;
    time_t start_time, end_time;

    srand(time(NULL));

    start_time = time(NULL);

    create_threads();

    end_time = time(NULL);

    for (i = 0; i < thread_count; i++) {
        print_fibonacci(i);
    }

    printf("Time taken to generate Fibonacci sequence: %ld seconds\n", end_time - start_time);

    return 0;
}