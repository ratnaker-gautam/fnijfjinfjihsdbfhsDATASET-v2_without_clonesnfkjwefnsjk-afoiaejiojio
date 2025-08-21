//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 10

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void* threadFunc(void* arg) {
    ThreadData* data = (ThreadData*) arg;
    int sum = 0;
    for (int i = data->start; i <= data->end; i++) {
        sum += i;
    }
    return (void*) sum;
}

int main() {
    int numThreads = 1;
    int size = MAX_SIZE / numThreads;
    ThreadData threads[MAX_THREADS];

    for (int i = 0; i < numThreads; i++) {
        threads[i].id = i + 1;
        threads[i].start = i * size;
        threads[i].end = (i == numThreads - 1)? MAX_SIZE - 1 : (i + 1) * size - 1;
    }

    clock_t startTime = clock();
    pthread_t threadIds[MAX_THREADS];
    for (int i = 0; i < numThreads; i++) {
        pthread_create(&threadIds[i], NULL, threadFunc, (void*) &threads[i]);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threadIds[i], (void**) &threads[i].start);
    }

    clock_t endTime = clock();
    double elapsedTime = (double) (endTime - startTime) / CLOCKS_PER_SEC;

    printf("Elapsed time: %.2f seconds\n", elapsedTime);

    return 0;
}