//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_NUM 1000000
#define NUM_THREADS 4

int primes[MAX_NUM];

void init_primes() {
    for(int i = 2; i < MAX_NUM; i++) {
        primes[i] = 1;
    }
    for(int i = 2; i*i <= MAX_NUM; i++) {
        if(primes[i]) {
            for(int j = i*i; j < MAX_NUM; j += i) {
                primes[j] = 0;
            }
        }
    }
}

void *thread_func(void *arg) {
    int start_num = *(int*)arg;
    int end_num = start_num + MAX_NUM/NUM_THREADS;

    for(int i = start_num; i < end_num; i++) {
        if(primes[i]) {
            printf("%d is a prime number\n", i);
        }
    }

    return NULL;
}

int main() {
    init_primes();

    pthread_t threads[NUM_THREADS];
    int thread_args[NUM_THREADS];

    for(int i = 0; i < NUM_THREADS; i++) {
        thread_args[i] = i*MAX_NUM/NUM_THREADS;
        pthread_create(&threads[i], NULL, thread_func, &thread_args[i]);
    }

    for(int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}