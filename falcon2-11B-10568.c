//Falcon2-11B DATASET v1.0 Category: Threading Library Implementation ; Style: mathematical
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Global Variables
int counter = 0;

// Function Prototypes
void* threadFunction(void* arg);

int main(int argc, char* argv[]) {
    // Create a new thread
    pthread_t thread;

    // Create an array of thread arguments
    int threads[5];

    // Initialize the array with thread IDs
    threads[0] = 1;
    threads[1] = 2;
    threads[2] = 3;
    threads[3] = 4;
    threads[4] = 5;

    // Create and start the threads
    for (int i = 0; i < 5; i++) {
        pthread_create(&thread, NULL, threadFunction, &threads[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < 5; i++) {
        pthread_join(thread, NULL);
    }

    // Print the final value of the counter
    printf("Counter: %d\n", counter);

    // Clean up
    return 0;
}

void* threadFunction(void* arg) {
    // Get the thread ID from the argument
    int threadID = *((int*) arg);

    // Increment the counter
    counter++;

    // Print the thread ID and the current value of the counter
    printf("Thread %d: Counter = %d\n", threadID, counter);

    // Wait for the thread to be joined
    pthread_join(pthread_self(), NULL);

    return NULL;
}