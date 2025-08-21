//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PLAYERS 3
#define WINNING_SCORE 50

pthread_mutex_t mutex;
int scores[NUM_PLAYERS] = {0};
int current_player = 0;

void* player_turn(void* arg) {
    int player_id = *((int*)arg);
    while (scores[player_id] < WINNING_SCORE) {
        pthread_mutex_lock(&mutex);

        // Check if it's the player's turn
        if (current_player == player_id) {
            int dice_roll = (rand() % 6) + 1; // Roll the dice (1-6)
            scores[player_id] += dice_roll;
            
            printf("Player %d rolled a %d! Total score: %d\n", player_id + 1, dice_roll, scores[player_id]);
            if (scores[player_id] >= WINNING_SCORE) {
                printf("Player %d wins with a score of %d!\n", player_id + 1, scores[player_id]);
            } else {
                // Move to the next player
                current_player = (current_player + 1) % NUM_PLAYERS;
            }
        }

        pthread_mutex_unlock(&mutex);
        usleep(100000); // Sleep for 100ms to simulate thinking time
    }
    return NULL;
}

int main() {
    pthread_t players[NUM_PLAYERS];
    int player_ids[NUM_PLAYERS];
    srand(time(NULL));
    
    pthread_mutex_init(&mutex, NULL);

    // Create player threads
    for (int i = 0; i < NUM_PLAYERS; i++) {
        player_ids[i] = i; // Store player IDs
        pthread_create(&players[i], NULL, player_turn, &player_ids[i]);
    }

    // Wait for all players to finish (they won't, due to scoring mechanics)
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}