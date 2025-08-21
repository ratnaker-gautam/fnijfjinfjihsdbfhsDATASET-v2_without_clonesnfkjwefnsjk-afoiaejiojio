//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

int *array;
int num_threads;
int thread_id;

void *runner(void *param) {
    int start = (int)param;
    int end = start + MAX_SIZE / num_threads;

    for (int i = start; i < end; i++) {
        array[i] = i * i;
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    num_threads = rand() % MAX_THREADS + 1;
    printf("Number of threads: %d\n", num_threads);

    array = malloc(MAX_SIZE * sizeof(int));

    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < num_threads; i++) {
        int start = i * MAX_SIZE / num_threads;
        int end = (i == num_threads - 1)? MAX_SIZE : (i + 1) * MAX_SIZE / num_threads;

        pthread_create(&threads[i], NULL, runner, (void *)start);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        if (array[i]!= i * i) {
            printf("Error: incorrect value at index %d\n", i);
            return 1;
        }
    }

    printf("All values are correct.\n");
    return 0;
}