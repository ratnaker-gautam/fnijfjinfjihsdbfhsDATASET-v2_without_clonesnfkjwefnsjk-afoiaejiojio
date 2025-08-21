//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define SIZE 1000000
#define PI 3.14159265358979323846

int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }
    for (int i = 2; i <= sqrt(num); i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

void *thread_func(void *arg) {
    int id = (int) arg;
    int start = id * SIZE / NUM_THREADS;
    int end = (id + 1) * SIZE / NUM_THREADS;

    for (int i = start; i < end; i++) {
        if (is_prime(i)) {
            printf("Prime number found: %d\n", i);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];

    srand(time(NULL));
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = rand() % NUM_THREADS;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}