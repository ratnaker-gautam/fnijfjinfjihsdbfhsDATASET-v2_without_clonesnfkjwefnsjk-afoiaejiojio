//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000000
#define NUM_THREADS 4

int is_prime(int num) {
    if (num <= 1) {
        return 0;
    }

    for (int i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }

    return 1;
}

void *thread_func(void *arg) {
    int thread_id = (int) arg;
    int start_num = thread_id * MAX_NUMBERS / NUM_THREADS;
    int end_num = (thread_id + 1) * MAX_NUMBERS / NUM_THREADS;

    for (int i = start_num; i < end_num; i++) {
        if (is_prime(i)) {
            printf("Prime number found: %d\n", i);
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}