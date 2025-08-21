//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// A Mysterious Tale of Parallel Threads and Shared Secrets...

// The Enchanted Forest: A Shared Memory Arena
int forest[100];

// The Sacred Tome: A Semaphore Guarding the Forest
sem_t tome;

// The Woodland Wanderers: Threads Traversing the Forest
void *wander(void *args) {
    int tid = (int)args;

    // Enter the Forest (Acquire the Semaphore)
    sem_wait(&tome);

    // Explore the Depths...
    for (int i = 0; i < 100; i++) {
        // Behold the Hidden Treasures... (Sleep for a Moment)
        usleep((rand() % 1000) + 1);
    }

    // Leave the Forest (Release the Semaphore)
    sem_post(&tome);

    // Thread Vanishes into the Mist...
    pthread_exit(NULL);
}

int main() {
    // Sow the Seeds of Destiny: Initialize Forest and Semaphore
    for (int i = 0; i < 100; i++) {
        forest[i] = rand() % 10;
    }
    sem_init(&tome, 0, 1);

    // Summon the Woodland Wanderers: Spawn Threads
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, wander, (void *)i);
    }

    // The Oracle Awaits... (Join Threads)
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    // Behold the Tapestry of Secrets: Print Forest
    for (int i = 0; i < 100; i++) {
        printf("%d ", forest[i]);
    }
    putchar('\n');

    // The Tale Unravels (Destroy Semaphore)
    sem_destroy(&tome);

    return 0;
}