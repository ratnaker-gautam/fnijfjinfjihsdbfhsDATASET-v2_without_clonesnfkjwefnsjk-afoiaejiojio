//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_PLAYERS 4
#define ROLLS_PER_PLAYER 3

typedef struct {
    int player_id;
    int scores[ROLLS_PER_PLAYER];
} Player;

void *roll_dice(void *arg) {
    Player *player = (Player *)arg;
    
    printf("Player %d is rolling the dice...\n", player->player_id + 1);
    
    for (int i = 0; i < ROLLS_PER_PLAYER; i++) {
        sleep(1); // Sleep to simulate time taken to roll the dice
        player->scores[i] = (rand() % 6) + 1; // Roll the dice (1-6)
        printf("Player %d rolled a %d\n", player->player_id + 1, player->scores[i]);
    }
    
    pthread_exit(0);
}

void display_scores(Player players[]) {
    printf("\nFinal Scores:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        int total_score = 0;
        printf("Player %d's rolls: ", players[i].player_id + 1);
        for (int j = 0; j < ROLLS_PER_PLAYER; j++) {
            printf("%d ", players[i].scores[j]);
            total_score += players[i].scores[j];
        }
        printf("| Total Score: %d\n", total_score);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    pthread_t threads[NUM_PLAYERS];
    Player players[NUM_PLAYERS];

    // Initialize players
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].player_id = i;
        for (int j = 0; j < ROLLS_PER_PLAYER; j++) {
            players[i].scores[j] = 0; // Initialize scores
        }
    }

    // Create player threads
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (pthread_create(&threads[i], NULL, roll_dice, (void *)&players[i]) != 0) {
            fprintf(stderr, "Error creating thread for Player %d\n", i + 1);
            exit(1);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display the scores
    display_scores(players);

    return 0;
}