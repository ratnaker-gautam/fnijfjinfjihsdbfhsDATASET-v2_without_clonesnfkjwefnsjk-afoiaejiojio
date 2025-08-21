//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

int data[MAX_SIZE];
int results[MAX_THREADS];
pthread_t threads[MAX_THREADS];

void *runner(void *param) {
    int id = *(int *) param;
    int sum = 0;
    int start = id * MAX_SIZE / MAX_THREADS;
    int end = (id == MAX_THREADS - 1)? MAX_SIZE : (id + 1) * MAX_SIZE / MAX_THREADS;

    for (int i = start; i < end; i++) {
        sum += data[i];
    }

    results[id] = sum;

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_SIZE; i++) {
        data[i] = rand() % 100;
    }

    int sum = 0;
    clock_t start = clock();

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, (void *) &i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    clock_t end = clock();
    double elapsed_time = (double) (end - start) / CLOCKS_PER_SEC;

    printf("Sum of all elements: %d\n", sum);
    printf("Elapsed time: %.2f seconds\n", elapsed_time);

    return 0;
}