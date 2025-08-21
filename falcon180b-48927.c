//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#define MAX_NUMBER 1000000
#define MAX_THREADS 4
#define THREAD_STACK_SIZE (1024 * 1024)

typedef struct {
    int start;
    int end;
} thread_data;

void *thread_func(void *arg) {
    thread_data *data = arg;
    int start = data->start;
    int end = data->end;

    for (int i = start; i <= end; i++) {
        if (is_prime(i)) {
            printf("%d ", i);
        }
    }

    pthread_exit(NULL);
}

int is_prime(int n) {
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

int main() {
    srand(time(NULL));

    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].start = rand() % MAX_NUMBER;
        data[i].end = data[i].start + MAX_NUMBER / MAX_THREADS;

        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}