//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_ITERATIONS 1000000
#define NUM_THREADS 4

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *runner(void *arg) {
    ThreadData *data = arg;
    int id = data->id;
    int start = data->start;
    int end = data->end;

    for (int i = start; i <= end; i++) {
        double x = i / (double) NUM_ITERATIONS;
        double y = sin(2 * M_PI * x);
        printf("Thread %d calculated y = %f for x = %f\n", id, y, x);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].start = i * (NUM_ITERATIONS / NUM_THREADS);
        data[i].end = (i + 1) * (NUM_ITERATIONS / NUM_THREADS) - 1;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}