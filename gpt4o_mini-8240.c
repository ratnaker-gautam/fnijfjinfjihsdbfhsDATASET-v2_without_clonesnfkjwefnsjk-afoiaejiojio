//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define ROLLS_PER_THREAD 10

// Structure to hold thread data
typedef struct {
    int thread_id;
    int rolls[ROLLS_PER_THREAD];
} thread_data_t;

// Function to simulate rolling a die
int roll_die() {
    return (rand() % 6) + 1; // Returns a number between 1 and 6
}

// Function to be executed by each thread
void* roll_dice(void* thread_arg) {
    thread_data_t* data = (thread_data_t*) thread_arg;
    printf("Thread %d rolling dice...\n", data->thread_id);
    
    for (int i = 0; i < ROLLS_PER_THREAD; i++) {
        data->rolls[i] = roll_die();
        // Simulate a small delay
        usleep(100000); // Sleep for 100ms
    }

    printf("Thread %d finished rolling dice.\n", data->thread_id);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    srand(time(NULL)); // Seed the random number generator

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        pthread_create(&threads[i], NULL, roll_dice, (void*)&thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print results
    printf("\nFinal Results:\n");
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Results from Thread %d: ", thread_data[i].thread_id);
        for (int j = 0; j < ROLLS_PER_THREAD; j++) {
            printf("%d ", thread_data[i].rolls[j]);
        }
        printf("\n");
    }

    return 0;
}