//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 10

int arr[MAX_SIZE];
int result = 0;

void sum(int start, int end) {
    int i;
    for (i = start; i <= end; i++) {
        result += arr[i];
    }
}

int main() {
    int i, n, numThreads;
    double startTime, endTime;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    srand(time(NULL));
    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    printf("Enter the number of threads: ");
    scanf("%d", &numThreads);

    if (numThreads > MAX_THREADS) {
        printf("Error: Maximum number of threads is %d\n", MAX_THREADS);
        exit(1);
    }

    pthread_t threads[numThreads];
    int threadId;
    int chunkSize = n / numThreads;

    startTime = clock();

    for (threadId = 0; threadId < numThreads; threadId++) {
        int start = threadId * chunkSize;
        int end = (threadId == numThreads - 1)? n - 1 : (threadId + 1) * chunkSize - 1;
        pthread_create(&threads[threadId], NULL, sum, (void *)&start);
        pthread_join(threads[threadId], NULL);
    }

    endTime = clock();

    printf("Result: %d\n", result);
    printf("Time taken: %.6f seconds\n", (double)(endTime - startTime) / CLOCKS_PER_SEC);

    return 0;
}