//Falcon2-11B DATASET v1.0 Category: Threading Library Implementation ; Style: puzzling
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_THREADS 10

// Function for the worker thread
void* workerThread(void* arg) {
    int threadId = *(int*) arg;
    char* str = (char*) malloc(100);
    sprintf(str, "Thread %d is working.", threadId);
    printf("%s\n", str);
    free(str);
    pthread_exit(NULL);
}

// Function to create and start a new thread
int createThread(void* arg) {
    pthread_t thread;
    int threadId = *(int*) arg;
    pthread_create(&thread, NULL, workerThread, (void*) &threadId);
    return 0;
}

// Function to join a thread
int joinThread(pthread_t* thread) {
    pthread_join(*thread, NULL);
    return 0;
}

int main() {
    int threadIds[MAX_THREADS];
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        threadIds[i] = i;
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        if (createThread(&threadIds[i])!= 0) {
            printf("Error creating thread.\n");
            return 1;
        }
        threads[i] = threadIds[i];
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        if (joinThread(&threads[i])!= 0) {
            printf("Error joining thread.\n");
            return 1;
        }
    }

    return 0;
}