//Falcon2-11B DATASET v1.0 Category: Mortgage Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *calculate(void *param) {
    int start = *((int *) param);
    int end = start + 4;
    double rate = 0.04;

    int i = start;
    int total_paid = 0;
    while (i < end) {
        double payment = (rate * (i * (i + 1)) / 2) / 12;
        total_paid += payment;
        printf("%d: %.2f\n", i, payment);
        pthread_mutex_lock(&mutex);
        pthread_mutex_unlock(&mutex);
        i++;
    }

    printf("Total paid: %.2f\n", total_paid);

    return NULL;
}

int main() {
    int start = 0;
    int end = 1000000;
    double rate = 0.04;

    pthread_t threads[NUM_THREADS];
    int *params[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        params[i] = &start;
        start += 100000;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, calculate, params[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}