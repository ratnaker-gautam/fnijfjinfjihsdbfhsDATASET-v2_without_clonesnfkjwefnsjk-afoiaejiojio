//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Define the function that will be executed by each thread
void *threadFunction(void *arg) {
    // Extract the thread ID from the argument
    int threadID = *(int *) arg;

    // Get the current CPU time of this thread
    clock_t startTime = clock();

    // Simulate some work being done by this thread
    for (int i = 0; i < 1000000; i++) {
        // Do something that takes time
        //...
    }

    // Get the end time of this thread
    clock_t endTime = clock();

    // Calculate the CPU time used by this thread
    double cpuTime = (double)(endTime - startTime) / CLOCKS_PER_SEC;

    // Print the CPU time used by this thread
    printf("Thread %d used %.2f seconds of CPU time.\n", threadID, cpuTime);

    return NULL;
}

// Define the function that will create the threads
void *createThreads(void *arg) {
    // Extract the number of threads from the argument
    int numThreads = *(int *) arg;

    // Create and start each thread
    for (int i = 0; i < numThreads; i++) {
        pthread_t thread;
        pthread_create(&thread, NULL, threadFunction, &i);
    }

    // Wait for all threads to finish
    pthread_exit(NULL);

    return NULL;
}

int main(int argc, char *argv[]) {
    // Check if the correct number of arguments was provided
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <number of threads>\n", argv[0]);
        return 1;
    }

    // Extract the number of threads from the command line argument
    int numThreads = atoi(argv[1]);

    // Create and start the threads
    void *status = createThreads(&numThreads);

    // Wait for all threads to finish
    pthread_exit(NULL);

    return 0;
}