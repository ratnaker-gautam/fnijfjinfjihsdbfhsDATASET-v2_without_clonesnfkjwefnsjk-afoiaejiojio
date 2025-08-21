//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int is_prime(int num);

void *prime_gen(void *arg);

int main() {
    int num_threads = 4;
    pthread_t threads[num_threads];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, prime_gen, (void*)NULL);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }

    for (int i = 2; i <= num/2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }

    return 1;
}

void *prime_gen(void *arg) {
    int num = rand() % 1000000;
    int count = 0;

    while (count < 10) {
        if (is_prime(num)) {
            printf("%d is a prime number\n", num);
            count++;
        }
        num = rand() % 1000000;
    }

    return NULL;
}