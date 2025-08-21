//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 5

// Structure to hold thread arguments
typedef struct {
    int thread_id;
    int rolls;
} thread_arg_t;

// Function to simulate dice rolling
void* roll_dice(void* args) {
    thread_arg_t* arg = (thread_arg_t*)args;
    int thread_id = arg->thread_id;
    int rolls = arg->rolls;

    printf("Thread %d started rolling %d times.\n", thread_id, rolls);
    for (int i = 0; i < rolls; i++) {
        // Simulate dice roll (1 to 6)
        int dice_roll = (rand() % 6) + 1;
        
        printf("Thread %d rolled a %d\n", thread_id, dice_roll);
        // Sleep for a short period for visual effect
        usleep(100000); // Sleep for 0.1 seconds
    }
    printf("Thread %d finished rolling.\n", thread_id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_arg_t args[NUM_THREADS];
    srand(time(NULL)); // Seed random number generator

    int rolls_per_thread = 5;

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].thread_id = i + 1;
        args[i].rolls = rolls_per_thread;

        int rc = pthread_create(&threads[i], NULL, roll_dice, (void*)&args[i]);
        if (rc) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have finished rolling!\n");
    return 0;
}