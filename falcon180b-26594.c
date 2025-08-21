//Falcon-180B DATASET v1.0 Category: Basic Unix-like Shell ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

// Maximum command length
#define MAX_COMMAND_LENGTH 1024

// Number of threads
#define NUM_THREADS 10

// Mutex for shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Array of threads
pthread_t threads[NUM_THREADS];

// Function to execute a command
void *execute_command(void *arg) {
    char *command = (char *) arg;

    // Execute the command
    system(command);

    // Exit the thread
    pthread_exit(NULL);
}

// Main function
int main(int argc, char *argv[]) {
    int i;

    // Check if the correct number of arguments were provided
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command>\n", argv[0]);
        return 1;
    }

    // Create the threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, execute_command, argv[1]);
    }

    // Wait for the threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}