//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define NUM_THREADS 4
#define MAX_DATA_SIZE 1000000
#define CHUNK_SIZE 10000

typedef struct {
    int id;
    int start;
    int end;
} ThreadData;

void *threadFunc(void *arg) {
    ThreadData *data = (ThreadData *) arg;
    int id = data->id;
    int start = data->start;
    int end = data->end;

    int sum = 0;
    for (int i = start; i < end; i++) {
        sum += i;
    }

    printf("Thread %d: sum of %d to %d is %d\n", id, start, end, sum);

    pthread_exit(NULL);
}

int main() {
    int numThreads = NUM_THREADS;
    pthread_t threads[numThreads];
    ThreadData data[numThreads];

    int dataSize = MAX_DATA_SIZE;
    int chunkSize = CHUNK_SIZE;

    int *dataArray = (int *) malloc(dataSize * sizeof(int));
    if (dataArray == NULL) {
        printf("Error: could not allocate memory for data array\n");
        return 1;
    }

    for (int i = 0; i < dataSize; i++) {
        dataArray[i] = i;
    }

    int chunkCount = dataSize / chunkSize;
    int remaining = dataSize % chunkSize;

    for (int i = 0; i < numThreads; i++) {
        data[i].id = i + 1;
        data[i].start = i * chunkSize;
        data[i].end = (i == numThreads - 1)? dataSize : (i + 1) * chunkSize;
    }

    clock_t startTime, endTime;
    double totalTime;

    startTime = clock();

    for (int i = 0; i < numThreads; i++) {
        pthread_create(&threads[i], NULL, threadFunc, &data[i]);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    endTime = clock();
    totalTime = (double) (endTime - startTime) / CLOCKS_PER_SEC;

    printf("Total time: %lf seconds\n", totalTime);

    free(dataArray);

    return 0;
}