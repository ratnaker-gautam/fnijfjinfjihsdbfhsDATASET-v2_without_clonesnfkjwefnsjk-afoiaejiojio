//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
    int range;
    bool is_prime[MAX_SIZE];
} ThreadData;

void *thread_func(void *arg) {
    ThreadData *data = arg;
    int start = data->start;
    int end = data->end;
    int range = data->range;

    for (int i = start; i < end; i += range) {
        if (i % 2 == 0) {
            data->is_prime[i] = false;
        } else {
            data->is_prime[i] = true;
        }
    }

    return NULL;
}

int main() {
    int num_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    ThreadData data;
    int max_range = MAX_SIZE / num_threads;

    data.id = 0;
    data.start = 0;
    data.end = max_range;
    data.range = max_range;

    for (int i = 0; i < num_threads; i++) {
        data.is_prime[i] = true;
        data.id = i;
        data.start = i * max_range;
        data.end = (i == num_threads - 1)? MAX_SIZE : (i + 1) * max_range;
        data.range = data.end - data.start;

        int rc = pthread_create(&threads[i], NULL, thread_func, &data);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    int count = 0;
    for (int i = 2; i <= MAX_SIZE; i++) {
        if (data.is_prime[i]) {
            count++;
        }
    }

    printf("Total prime numbers: %d\n", count);

    return 0;
}