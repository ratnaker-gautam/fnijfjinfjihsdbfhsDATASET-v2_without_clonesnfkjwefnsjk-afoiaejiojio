//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define NUM_RACERS 5
#define FINISH_LINE 50

typedef struct {
    int id;
    int position;
    pthread_mutex_t *mutex;
} Racer;

// Function for each racer's thread
void* race(void* arg) {
    Racer* racer = (Racer*)arg;
    while (racer->position < FINISH_LINE) {
        usleep(rand() % 100000); // Simulate some work
        pthread_mutex_lock(racer->mutex);
        if (racer->position < FINISH_LINE) {
            racer->position++;
            printf("Racer %d is at position %d\n", racer->id, racer->position);
        }
        pthread_mutex_unlock(racer->mutex);
    }
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed random number generator

    pthread_t threads[NUM_RACERS];
    Racer racers[NUM_RACERS];
    pthread_mutex_t mutex;
    pthread_mutex_init(&mutex, NULL);

    // Initialize racers and create threads
    for (int i = 0; i < NUM_RACERS; i++) {
        racers[i].id = i + 1; // Racer IDs start at 1
        racers[i].position = 0; // Start at the beginning
        racers[i].mutex = &mutex; // Share the same mutex
        pthread_create(&threads[i], NULL, race, (void*)&racers[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_RACERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    pthread_mutex_destroy(&mutex);
    printf("The race is over! All racers have finished.\n");

    return 0;
}