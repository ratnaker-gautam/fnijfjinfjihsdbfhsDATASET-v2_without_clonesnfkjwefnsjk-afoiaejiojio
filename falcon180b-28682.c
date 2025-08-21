//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_NUM 100000000

int is_prime(int num) {
    if (num <= 1)
        return 0;
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0)
            return 0;
    }
    return 1;
}

void *sum_primes(void *arg) {
    int start = (int) arg;
    int count = 0;
    int sum = 0;

    for (int i = start; i <= MAX_NUM; i++) {
        if (is_prime(i)) {
            count++;
            sum += i;
        }
    }

    printf("Thread %d found %d primes with sum %d\n", (int) arg, count, sum);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int start[NUM_THREADS];
    int end[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        start[i] = MAX_NUM / NUM_THREADS * i;
        end[i] = start[i] + MAX_NUM / NUM_THREADS;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_primes, (void *) &start[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}