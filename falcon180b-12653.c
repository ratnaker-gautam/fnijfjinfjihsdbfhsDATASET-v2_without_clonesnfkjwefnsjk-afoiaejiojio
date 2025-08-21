//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_PRIMES 1000000
#define MAX_THREADS 8

bool is_prime(int n) {
    if (n <= 1) {
        return false;
    }
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

void *generate_primes(void *arg) {
    int thread_id = (int) arg;
    int start_num = thread_id * (MAX_PRIMES / MAX_THREADS) + 2;
    int end_num = (thread_id + 1) * (MAX_PRIMES / MAX_THREADS) - 1;
    int count = 0;

    for (int i = start_num; i <= end_num; i++) {
        if (is_prime(i)) {
            printf("%d ", i);
            count++;
        }
        if (count >= MAX_PRIMES) {
            break;
        }
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_primes, (void *) i);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}