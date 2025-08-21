//Falcon-180B DATASET v1.0 Category: Recursive ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define MAX 1000000
#define NUM_THREADS 4

int count = 0;
int is_prime[MAX];
int prime_count = 0;

void sieve(int num) {
    int i, j;
    for (i = num; i < MAX; i += NUM_THREADS) {
        if (is_prime[i] == 0) {
            for (j = i * i; j < MAX; j += i) {
                is_prime[j] = 1;
            }
            prime_count++;
        }
    }
}

void *thread_sieve(void *arg) {
    int start_num = *(int *) arg;
    sieve(start_num);
    return NULL;
}

int main() {
    int i;
    for (i = 2; i < MAX; i++) {
        is_prime[i] = 0;
    }
    is_prime[0] = is_prime[1] = 1;
    count = 0;
    prime_count = 0;

    pthread_t threads[NUM_THREADS];
    int thread_args[NUM_THREADS];

    srand(time(NULL));
    for (i = 0; i < NUM_THREADS; i++) {
        thread_args[i] = rand() % MAX;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_sieve, (void *) &thread_args[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total prime numbers found: %d\n", prime_count);
    printf("Execution time: %.2f seconds\n", (double) clock() / CLOCKS_PER_SEC);

    return 0;
}