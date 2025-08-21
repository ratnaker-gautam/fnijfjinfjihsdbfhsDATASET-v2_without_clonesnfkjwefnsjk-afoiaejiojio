//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_NUM 1000000

int is_prime(int num);
void *thread_func(void *arg);

int main() {
    pthread_t threads[NUM_THREADS];
    int nums[NUM_THREADS];
    int i, j;

    for (i = 0; i < NUM_THREADS; i++) {
        nums[i] = i * (MAX_NUM / NUM_THREADS) + 1;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)&nums[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }

    int i;
    for (i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }

    return 1;
}

void *thread_func(void *arg) {
    int num = *((int *)arg);
    int count = 0;

    while (count < 10) {
        if (is_prime(num)) {
            printf("%d is a prime number\n", num);
            count++;
        }
        num++;
    }

    return NULL;
}