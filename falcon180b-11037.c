//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8
#define MIN_VALUE -100
#define MAX_VALUE 100
#define PI 3.14159265358979323846

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *threadFunction(void *param) {
    ThreadData *data = param;
    int start = data->start;
    int end = data->end;
    int id = data->id;

    for (int i = start; i <= end; i++) {
        double x = (double)i / MAX_SIZE;
        double y = sin(2 * PI * x);
        double z = cos(2 * PI * x);
        double result = x + y + z;
        if (result < MIN_VALUE || result > MAX_VALUE) {
            printf("Thread %d found invalid result: %f\n", id, result);
            exit(1);
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    int numThreads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    ThreadData data[MAX_THREADS];

    for (int i = 0; i < numThreads; i++) {
        data[i].id = i + 1;
        data[i].start = i * MAX_SIZE / numThreads;
        data[i].end = (i + 1) * MAX_SIZE / numThreads;
        pthread_create(&threads[i], NULL, threadFunction, &data[i]);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads completed successfully.\n");

    return 0;
}