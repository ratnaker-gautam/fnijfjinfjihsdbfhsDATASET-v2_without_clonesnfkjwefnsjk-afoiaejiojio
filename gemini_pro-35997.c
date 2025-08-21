//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: puzzling
// A puzzling adventure in threading labyrinth

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// A mysterious treasure chest, guarded by a semaphore
sem_t chest;

// A thread that attempts to open the chest
void *thief(void *arg) {
    sem_wait(&chest);           // Try to open the chest
    printf("Eureka! The treasure is mine!\n");
    sleep(rand() % 5);         // Bask in the glory
    sem_post(&chest);          // Close the chest
    return NULL;
}

// A thread that guards the chest
void *guard(void *arg) {
    while (1) {
        sem_wait(&chest);       // Wait for a thief to approach
        printf("Halt! Who goes there?\n");
        sleep(rand() % 3);     // Assess the threat
        printf("You shall not pass!\n");
        sem_post(&chest);      // Close the chest
    }
    return NULL;
}

int main() {
    sem_init(&chest, 0, 1);   // Initialize the chest semaphore

    pthread_t threads[10];     // A team of daring thieves and valiant guards

    // Create the threads
    for (int i = 0; i < 5; i++) {
        pthread_create(&threads[i], NULL, thief, NULL);
    }
    for (int i = 5; i < 10; i++) {
        pthread_create(&threads[i], NULL, guard, NULL);
    }

    // Let the adventure unfold
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}