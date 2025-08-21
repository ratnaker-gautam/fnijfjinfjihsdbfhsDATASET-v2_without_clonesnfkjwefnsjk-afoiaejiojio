//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_PLAYERS 10
#define MAX_DB_SIZE 100

// Database structure
typedef struct {
    char name[32];
    int score;
} Player;

// Database
Player db[MAX_DB_SIZE];
int db_size = 0;

// Semaphore to protect database
sem_t db_sem;

// Player thread function
void *player_thread(void *arg) {
    // Get player ID
    int id = *(int *)arg;

    // Loop until player exits
    while (1) {
        // Lock database
        sem_wait(&db_sem);

        // Get player score
        int score = db[id].score;

        // Print player score
        printf("Player %d: %d\n", id, score);

        // Unlock database
        sem_post(&db_sem);

        // Sleep for a random amount of time
        sleep(rand() % 5 + 1);
    }

    return NULL;
}

int main() {
    // Initialize semaphore
    sem_init(&db_sem, 0, 1);

    // Create player threads
    pthread_t players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        // Create player thread
        pthread_create(&players[i], NULL, player_thread, (void *)&i);
    }

    // Join player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        // Join player thread
        pthread_join(players[i], NULL);
    }

    // Destroy semaphore
    sem_destroy(&db_sem);

    return 0;
}