//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define NUM_PLAYERS 4
#define BOARD_SIZE 10
#define WINNING_SCORE 20

typedef struct {
    int player_id;
    int score;
    int position;
    sem_t *sem;
} Player;

void *play_game(void *arg) {
    Player *player = (Player *)arg;
    int move;

    while (player->score < WINNING_SCORE) {
        // Wait for the player's turn
        sem_wait(player->sem);

        // Simulate rolling a dice
        move = (rand() % 6) + 1; // Dice roll from 1 to 6
        player->position += move;

        // Boundary check
        if (player->position >= BOARD_SIZE) {
            player->position = BOARD_SIZE;
        }

        // Update player's score
        player->score += move;

        // Output the player's current status
        printf("Player %d rolled a %d and moved to position %d. Current Score: %d\n", 
                player->player_id, move, player->position, player->score);

        // Check if player reached winning score
        if (player->score >= WINNING_SCORE) {
            printf("Player %d wins with a score of %d!\n", player->player_id, player->score);
            exit(0); // End the program when a player wins
        }

        // Allow the next player to play
        sem_post(player->sem);

        // Pause for a while to visualize turns
        usleep(500000); // Sleep for 0.5 seconds
    }
    return NULL;
}

int main() {
    pthread_t players[NUM_PLAYERS];
    Player player_data[NUM_PLAYERS];
    sem_t semaphore;

    // Initialize random number generator
    srand(time(NULL));

    // Initialize semaphore
    sem_init(&semaphore, 0, 1); // Start with one thread allowed

    // Create player threads
    for (int i = 0; i < NUM_PLAYERS; i++) {
        player_data[i].player_id = i + 1; // Player IDs from 1 to NUM_PLAYERS
        player_data[i].score = 0;
        player_data[i].position = 0;
        player_data[i].sem = &semaphore; // All players share the same semaphore

        pthread_create(&players[i], NULL, play_game, &player_data[i]);
    }

    // Wait for all player threads to finish (will not actually return until someone wins)
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    // Destroy the semaphore
    sem_destroy(&semaphore);

    return 0;
}