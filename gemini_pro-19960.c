//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

// Thread data structure
typedef struct {
    char *name;
    int id;
    pthread_t thread;
    int completed;
} ThreadData;

// Thread function
void *thread_function(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    // Print a message
    printf("Thread %s (ID: %d) started.\n", data->name, data->id);

    // Simulate work
    sleep(1);

    // Mark thread as completed
    data->completed = 1;

    // Print a message
    printf("Thread %s (ID: %d) completed.\n", data->name, data->id);

    return NULL;
}

// Main function
int main() {
    // Create thread data structures
    ThreadData threads[3];

    // Create threads
    for (int i = 0; i < 3; i++) {
        threads[i].name = malloc(16);
        threads[i].id = i + 1;
        threads[i].completed = 0;
        pthread_create(&threads[i].thread, NULL, thread_function, &threads[i]);
    }

    // Wait for threads to complete
    while (1) {
        int all_completed = 1;
        for (int i = 0; i < 3; i++) {
            if (!threads[i].completed) {
                all_completed = 0;
                break;
            }
        }
        if (all_completed) {
            break;
        }
    }

    // Print a message
    printf("All threads completed.\n");

    // Join threads
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i].thread, NULL);
    }

    // Free thread data structures
    for (int i = 0; i < 3; i++) {
        free(threads[i].name);
    }

    return 0;
}