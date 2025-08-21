//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_PLAYERS 4
#define MAX_SCORE 100

// Structure to hold player information
typedef struct {
    int id;
    int score;
    pthread_mutex_t *mutex;
    int *gameActive;
} Player;

// Function prototypes
void* player_action(void* arg);
void announce_winner(Player* players);

int main() {
    pthread_t threads[NUM_PLAYERS];
    Player players[NUM_PLAYERS];
    pthread_mutex_t mutex;
    int gameActive = 1;

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Seed random number generator
    srand(time(NULL));

    // Create player threads
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].id = i + 1;
        players[i].score = 0;
        players[i].mutex = &mutex;
        players[i].gameActive = &gameActive;

        pthread_create(&threads[i], NULL, player_action, (void*)&players[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Announce the winner
    announce_winner(players);

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);
    return 0;
}

void* player_action(void* arg) {
    Player* player = (Player*)arg;

    while (*(player->gameActive)) {
        usleep(rand() % 100000); // Simulate action delay

        // Lock the mutex to update score
        pthread_mutex_lock(player->mutex);

        // Check if game is still active
        if (*(player->gameActive) && player->score < MAX_SCORE) {
            player->score += rand() % 10; // Random score increment
            printf("Player %d scored! Current score: %d\n", player->id, player->score);
        }
        
        // Check if player has reached max score
        if (player->score >= MAX_SCORE) {
            *(player->gameActive) = 0; // End the game
            printf("Player %d wins!\n", player->id);
        }

        pthread_mutex_unlock(player->mutex); // Unlock the mutex
    }

    return NULL;
}

void announce_winner(Player* players) {
    int winningScore = 0;
    int winnerId = -1;

    // Determine the winner
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (players[i].score > winningScore) {
            winningScore = players[i].score;
            winnerId = players[i].id;
        }
    }

    printf("The overall winner is Player %d with a score of %d!\n", winnerId, winningScore);
}