//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int count;
} thread_data;

void *sum_thread(void *arg) {
    thread_data *data = (thread_data *) arg;
    int i;
    int sum = 0;

    for (i = data->id; i < SIZE; i += MAX_THREADS) {
        sum += i;
    }

    data->count = sum;

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    thread_data data[MAX_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i * SIZE / MAX_THREADS;
        data[i].count = 0;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, (void *) &data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    int total_sum = 0;

    for (i = 0; i < MAX_THREADS; i++) {
        total_sum += data[i].count;
    }

    printf("Total sum: %d\n", total_sum);

    return 0;
}