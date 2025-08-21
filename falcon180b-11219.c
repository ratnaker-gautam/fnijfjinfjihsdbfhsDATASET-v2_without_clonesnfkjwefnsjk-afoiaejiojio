//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 8

typedef struct {
    int start;
    int end;
} ThreadData;

void *runner(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }
    pthread_exit(0);
}

int main(int argc, char *argv[]) {
    int numThreads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    int size = MAX_SIZE;
    int chunkSize = size / numThreads;

    srand(time(NULL));

    int arr[MAX_SIZE];
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    ThreadData data[MAX_THREADS];
    for (int i = 0; i < numThreads; i++) {
        data[i].start = i * chunkSize;
        data[i].end = (i == numThreads - 1)? size - 1 : (i + 1) * chunkSize - 1;
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_create(&threads[i], NULL, runner, &data[i]);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    int totalSum = 0;
    for (int i = 0; i < numThreads; i++) {
        totalSum += data[i].end - data[i].start + 1;
    }

    printf("Total sum: %d\n", totalSum);

    return 0;
}