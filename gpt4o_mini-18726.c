//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_RUNNERS 5
#define RACE_DISTANCE 25

// Structure to hold runner's information
typedef struct {
    int id;
    int distance_covered;
    pthread_mutex_t *mutex;
} Runner;

// Function for each runner's thread
void *run_race(void *arg) {
    Runner *runner = (Runner *)arg;

    while (runner->distance_covered < RACE_DISTANCE) {
        usleep(rand() % 100000); // Simulate the time taken for each step

        // Lock the mutex to update distance safely
        pthread_mutex_lock(runner->mutex);
        runner->distance_covered++;
        
        // Print the current state of the runner
        printf("Runner %d has covered %d distance.\n", runner->id, runner->distance_covered);
        pthread_mutex_unlock(runner->mutex);
    }

    printf("Runner %d has finished the race!\n", runner->id);
    return NULL;
}

int main() {
    pthread_t runners[NUM_RUNNERS];
    Runner runner_data[NUM_RUNNERS];
    pthread_mutex_t mutex;

    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    srand(time(NULL)); // Seed the random number generator

    // Create and start threads
    for (int i = 0; i < NUM_RUNNERS; i++) {
        runner_data[i].id = i + 1;  // Runner IDs are 1 to NUM_RUNNERS
        runner_data[i].distance_covered = 0;
        runner_data[i].mutex = &mutex;

        if (pthread_create(&runners[i], NULL, run_race, (void *)&runner_data[i]) != 0) {
            fprintf(stderr, "Error creating thread for Runner %d\n", i + 1);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_RUNNERS; i++) {
        pthread_join(runners[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&mutex);
    printf("All runners have finished! What an exhilarating race!\n");

    return 0;
}