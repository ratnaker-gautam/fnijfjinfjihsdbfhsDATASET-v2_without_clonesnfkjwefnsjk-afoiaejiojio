//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_NUM 1000000
#define NUM_THREADS 4

typedef struct {
    int num;
    int is_prime;
} PrimeThreadData;

void *is_prime(void *arg) {
    PrimeThreadData *data = (PrimeThreadData *) arg;
    int num = data->num;
    int is_prime = true;

    if (num <= 1) {
        is_prime = false;
    }
    else if (num == 2) {
        is_prime = true;
    }
    else if (num % 2 == 0) {
        is_prime = false;
    }
    else {
        for (int i = 3; i <= num / 2; i += 2) {
            if (num % i == 0) {
                is_prime = false;
                break;
            }
        }
    }

    data->is_prime = is_prime;
    pthread_exit(NULL);
}

int main(int argc, char **argv) {
    srand(time(NULL));

    int primes[MAX_NUM];
    int num_primes = 0;

    for (int i = 2; num_primes < MAX_NUM; i++) {
        if (is_prime(i)) {
            primes[num_primes++] = i;
        }
    }

    int num_threads = NUM_THREADS;
    pthread_t threads[NUM_THREADS];
    PrimeThreadData thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].num = primes[i * (MAX_NUM / NUM_THREADS)];
        thread_data[i].is_prime = true;
        pthread_create(&threads[i], NULL, is_prime, (void *) &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total number of prime numbers found: %d\n", num_primes);

    return 0;
}