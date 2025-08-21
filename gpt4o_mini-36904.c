//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_THREADS 4

typedef struct {
    int level;
    int value;
} ThreadData;

// Function to be executed by each thread
void* recursiveFunction(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int level = data->level;
    int value = data->value;

    // Base case: If the level is 0, print value
    if (level == 0) {
        printf("Thread %lu: Reached level 0 with value %d\n", pthread_self(), value);
        free(data);
        return NULL;
    }

    // Print current level and value
    printf("Thread %lu: Current level %d with value %d, creating next thread\n", 
            pthread_self(), level, value);

    // Prepare data for next thread
    ThreadData* nextData = malloc(sizeof(ThreadData));
    nextData->level = level - 1;
    nextData->value = value * 2; // Doubling the value for the next thread

    // Create the next thread
    pthread_t nextThread;
    if (pthread_create(&nextThread, NULL, recursiveFunction, nextData)) {
        fprintf(stderr, "Error creating thread\n");
        free(nextData);
        free(data);
        return NULL; 
    }

    // Wait for the next thread to finish
    if (pthread_join(nextThread, NULL)) {
        fprintf(stderr, "Error joining thread\n");
        free(data);
        return NULL; 
    }

    // Clean up
    free(data);
    return NULL;
}

// Main function
int main(int argc, char* argv[]) {
    // Check for proper usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <depth>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int depth = atoi(argv[1]);
    if (depth < 0 || depth > MAX_THREADS) {
        fprintf(stderr, "Depth should be between 0 and %d\n", MAX_THREADS);
        return EXIT_FAILURE;
    }

    // Initial data for the top-level thread
    ThreadData* initialData = malloc(sizeof(ThreadData));
    initialData->level = depth;
    initialData->value = 1; // Starting value

    // Create the first thread
    pthread_t initialThread;
    if (pthread_create(&initialThread, NULL, recursiveFunction, initialData)) {
        fprintf(stderr, "Error creating initial thread\n");
        free(initialData);
        return EXIT_FAILURE;
    }

    // Wait for the initial thread to finish
    if (pthread_join(initialThread, NULL)) {
        fprintf(stderr, "Error joining initial thread\n");
        return EXIT_FAILURE;
    }

    printf("All threads completed successfully.\n");
    return EXIT_SUCCESS;
}