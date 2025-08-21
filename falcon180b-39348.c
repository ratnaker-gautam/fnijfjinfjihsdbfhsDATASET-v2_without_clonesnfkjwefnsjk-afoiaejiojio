//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define MAX_NUM 1000000
#define NUM_THREADS 4

int isPrime[MAX_NUM];
int count = 0;

void initIsPrime() {
    for (int i = 2; i <= MAX_NUM; i++) {
        isPrime[i] = 1;
    }
    isPrime[0] = isPrime[1] = 0;
}

void *findPrime(void *arg) {
    int start = *(int *) arg;
    int end = start + MAX_NUM / NUM_THREADS;

    for (int i = start; i <= end; i++) {
        if (isPrime[i]) {
            count++;
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    initIsPrime();

    pthread_t threads[NUM_THREADS];
    int threadArgs[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        threadArgs[i] = i * MAX_NUM / NUM_THREADS;
        pthread_create(&threads[i], NULL, findPrime, &threadArgs[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Found %d prime numbers.\n", count);

    return 0;
}