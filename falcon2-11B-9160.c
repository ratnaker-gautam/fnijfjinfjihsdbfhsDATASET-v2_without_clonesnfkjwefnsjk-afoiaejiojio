//Falcon2-11B DATASET v1.0 Category: Error handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>

jmp_buf exception_handler;

void* ThreadFunction(void* threadID) {
    int threadIDValue = *((int*) threadID);
    int result = 0;

    if (threadIDValue % 2 == 0) {
        result = setjmp(exception_handler);
        if (result == 0) {
            fprintf(stderr, "Error occurred in thread %d\n", threadIDValue);
            exit(1);
        } else {
            printf("Thread %d completed successfully\n", threadIDValue);
        }
    } else {
        printf("Thread %d completed successfully\n", threadIDValue);
    }

    return NULL;
}

int main() {
    int numThreads = 5;
    pthread_t threads[numThreads];
    int threadResults[numThreads];

    for (int i = 0; i < numThreads; i++) {
        threadResults[i] = 0;
        if (pthread_create(&threads[i], NULL, ThreadFunction, &threadResults[i])!= 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(1);
        }
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < numThreads; i++) {
        if (threadResults[i]!= 0) {
            fprintf(stderr, "Error occurred in thread %d\n", i);
            exit(1);
        }
    }

    return 0;
}