//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>

#define MAX_THREADS 8
#define MAX_DATA_SIZE 1000000

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *runner(void *param) {
    ThreadData *data = param;
    int id = data->id;
    int start = data->start;
    int end = data->end;

    for (int i = start; i < end; i++) {
        double x = (double)i / (double)end;
        double y = sin(x * M_PI * 2);
        printf("[Thread %d] Calculated value for index %d: %f\n", id, i, y);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    srand(time(NULL));

    for (int i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].start = i * MAX_DATA_SIZE / MAX_THREADS;
        data[i].end = (i + 1) * MAX_DATA_SIZE / MAX_THREADS - 1;
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}