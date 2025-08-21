//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

int array[ARRAY_SIZE];

void *runner(void *arg) {
    int i;
    int start = *(int *) arg;
    int end = start + ARRAY_SIZE / NUM_THREADS;

    for (i = start; i < end; i++) {
        array[i] = i * 2;
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, runner, &ids[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Array filled with even numbers.\n");

    for (i = 0; i < ARRAY_SIZE; i++) {
        if (array[i] % 2!= 0) {
            printf("Error: Array contains odd number at index %d.\n", i);
            exit(1);
        }
    }

    printf("All even numbers found.\n");

    return 0;
}