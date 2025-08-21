//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 1000000
#define MAX_THREADS 4

int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= n / 2; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

void *find_primes(void *arg) {
    int thread_id = (int)arg;
    int start = thread_id * MAX_NUM / MAX_THREADS;
    int end = (thread_id + 1) * MAX_NUM / MAX_THREADS;

    for (int i = start; i < end; i++) {
        if (is_prime(i)) {
            printf("Prime number found: %d\n", i);
        }
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    int rc;
    srand(time(NULL));

    for (int i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, find_primes, (void *)i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}