//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_THREADS 4

int data[100000];
int results[NUM_THREADS];

void *sum_thread(void *arg) {
    int start = *(int *) arg;
    int end = start + 25000;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += data[i];
    }

    results[*(int *) arg] = sum;

    return NULL;
}

int main() {
    int i;

    for (i = 0; i < 100000; i++) {
        data[i] = i;
    }

    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (i = 0; i < NUM_THREADS; i++) {
        total_sum += results[i];
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}