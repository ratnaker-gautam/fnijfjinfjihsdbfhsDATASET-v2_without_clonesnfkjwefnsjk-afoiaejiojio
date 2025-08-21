//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

#define N 1000000
#define MAX_THREADS 8

typedef struct {
    int id;
    int start;
    int end;
    int sum;
} thread_data_t;

void *sum_thread(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;
    int sum = 0;

    for (i = data->start; i <= data->end; i++) {
        sum += i;
    }

    data->sum = sum;

    return NULL;
}

int main() {
    int i;
    int sum = 0;
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].start = rand() % N;
        data[i].end = data[i].start + N / MAX_THREADS;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, sum_thread, &data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        sum += data[i].sum;
    }

    printf("The sum of all numbers from 0 to %d is %d\n", N, sum);

    return 0;
}