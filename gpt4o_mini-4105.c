//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_THREADS 5
#define ROLLS_PER_THREAD 10

pthread_mutex_t mutex;

void* roll_dice(void* arg) {
    int thread_id = *(int*)arg;
    int i, roll;
    
    for (i = 0; i < ROLLS_PER_THREAD; i++) {
        roll = (rand() % 6) + 1; // Roll a dice (1-6)
        
        pthread_mutex_lock(&mutex);
        printf("Thread %d rolled: %d\n", thread_id, roll);
        pthread_mutex_unlock(&mutex);
        
        usleep(100000); // Sleep for 100ms before next roll
    }
    
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];
    pthread_mutex_init(&mutex, NULL);
    
    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i + 1; // Thread IDs start from 1
        if (pthread_create(&threads[i], NULL, roll_dice, (void*)&thread_ids[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Clean up
    pthread_mutex_destroy(&mutex);
    printf("All threads completed their rolls. Exiting program.\n");

    return 0;
}