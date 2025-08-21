//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 10

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Flag to indicate if all threads have finished
int finished = 0;

// Function to be executed by each thread
void *roll_dice(void *arg) {
    // Seed random number generator with current time
    srand(time(NULL));

    // Roll dice 100 times
    for (int i = 0; i < 100; i++) {
        // Lock mutex before entering critical section
        pthread_mutex_lock(&mutex);

        // Print thread ID and dice roll
        printf("Thread %ld rolled: %d\n", (long) pthread_self(), rand() % 6 + 1);

        // Unlock mutex after leaving critical section
        pthread_mutex_unlock(&mutex);

        // Sleep for a random amount of time between 0 and 1 second
        usleep(rand() % 1000000);
    }

    // Signal that this thread has finished
    finished++;

    return NULL;
}

int main() {
    // Create an array of threads
    pthread_t threads[NUM_THREADS];

    // Create each thread
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, roll_dice, NULL);
    }

    // Wait for all threads to finish
    while (finished < NUM_THREADS) {
        usleep(100000);
    }

    // Print total number of dice rolls
    printf("Total dice rolls: %d\n", 100 * NUM_THREADS);

    return 0;
}