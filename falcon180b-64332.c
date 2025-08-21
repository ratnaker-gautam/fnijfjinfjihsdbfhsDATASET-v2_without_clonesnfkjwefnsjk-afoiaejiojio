//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define LENGTH 1000000
#define NUM_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
} thread_data;

void *runner(void *param);

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];
    thread_data data[NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].start = i * LENGTH / NUM_THREADS;
        data[i].end = (i + 1) * LENGTH / NUM_THREADS - 1;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    thread_data *data = param;
    int id = data->id;
    int start = data->start;
    int end = data->end;

    for (int i = start; i <= end; i++) {
        int sum = 0;
        for (int j = 1; j <= i; j++) {
            sum += rand() % 2;
        }
        printf("Thread %d calculated the sum of %d random numbers from 1 to %d as %d\n", id, i, i, sum);
    }

    return NULL;
}