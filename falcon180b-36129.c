//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 10
#define NUM_PRIMES 10

int primes[NUM_PRIMES] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
int num_primes = NUM_PRIMES;

void *generate_prime(void *arg) {
    int i, j;
    int *prime = (int *) arg;

    for (i = 0; i < num_primes; i++) {
        *prime = primes[i];
        for (j = 2; j < *prime; j++) {
            if (*prime % j == 0) {
                break;
            }
        }
        if (j == *prime) {
            return (void *) 0;
        }
    }

    return (void *) -1;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i, ret;
    int prime;

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        ret = pthread_create(&threads[i], NULL, generate_prime, (void *) &prime);
        if (ret!= 0) {
            printf("Error: Unable to create thread, %d\n", ret);
            exit(-1);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret!= 0) {
            printf("Error: Unable to join thread, %d\n", ret);
            exit(-1);
        }
    }

    printf("Prime number: %d\n", prime);

    return 0;
}