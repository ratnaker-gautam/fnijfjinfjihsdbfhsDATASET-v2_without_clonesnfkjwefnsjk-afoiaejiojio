//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Dennis Ritchie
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

void *runner(void *data) {
    ThreadData *threadData = (ThreadData *) data;
    int start = threadData->start;
    int end = threadData->end;
    int sum = 0;

    for (int i = start; i < end; i++) {
        sum += i;
    }

    pthread_exit(0);
}

int main(int argc, char **argv) {
    int numThreads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];
    int sizes[MAX_THREADS];
    int totalSize = MAX_SIZE;

    srand(time(NULL));

    for (int i = 0; i < numThreads; i++) {
        sizes[i] = rand() % totalSize;
    }

    int index = 0;
    for (int i = 0; i < numThreads; i++) {
        pthread_create(&threads[i], NULL, runner, &index);
        index++;
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Total sum: %d\n", totalSize * (totalSize + 1) / 2);

    return 0;
}