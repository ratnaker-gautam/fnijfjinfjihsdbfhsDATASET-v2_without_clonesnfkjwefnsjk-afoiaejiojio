//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// The suspects and their alibis
const char *suspects[] = {"Colonel Mustard", "Miss Scarlett", "Professor Plum", "Mrs. White", "Mr. Green", "Mrs. Peacock"};
const char *alibis[] = {"In the library", "In the dining room", "In the conservatory", "In the billiard room", "In the lounge", "In the hall"};

// The evidence
int evidence[6] = {0, 0, 0, 0, 0, 0};

// The mutexes
pthread_mutex_t mutexes[6];

// The semaphores
sem_t sems[6];

// The threads
pthread_t threads[6];

// The thread function
void *thread_function(void *arg) {
    int suspect = (int)arg;

    // Acquire the mutex
    pthread_mutex_lock(&mutexes[suspect]);

    // Check the evidence
    if (evidence[suspect] == 0) {
        // The suspect is innocent
        printf("%s is innocent.\n", suspects[suspect]);
    } else {
        // The suspect is guilty
        printf("%s is guilty.\n", suspects[suspect]);
    }

    // Release the mutex
    pthread_mutex_unlock(&mutexes[suspect]);

    // Signal the semaphore
    sem_post(&sems[suspect]);

    return NULL;
}

int main() {
    // Initialize the mutexes
    for (int i = 0; i < 6; i++) {
        pthread_mutex_init(&mutexes[i], NULL);
    }

    // Initialize the semaphores
    for (int i = 0; i < 6; i++) {
        sem_init(&sems[i], 0, 0);
    }

    // Create the threads
    for (int i = 0; i < 6; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *)i);
    }

    // Wait for the threads to finish
    for (int i = 0; i < 6; i++) {
        sem_wait(&sems[i]);
    }

    // Destroy the mutexes
    for (int i = 0; i < 6; i++) {
        pthread_mutex_destroy(&mutexes[i]);
    }

    // Destroy the semaphores
    for (int i = 0; i < 6; i++) {
        sem_destroy(&sems[i]);
    }

    return 0;
}