//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define NUM_PLAYERS 4
#define NUM_ROLLS 5

typedef struct {
    int player_id;
    int dice_rolls[NUM_ROLLS];
} Player;

void* roll_dice(void* arg) {
    Player* player = (Player*)arg;
    printf("Player %d is rolling dice...\n", player->player_id);
    
    for (int i = 0; i < NUM_ROLLS; i++) {
        player->dice_rolls[i] = (rand() % 6) + 1; // Dice rolls from 1 to 6
        printf("Player %d rolled a %d\n", player->player_id, player->dice_rolls[i]);
        sleep(1); // simulate time taken to roll
    }
    
    return NULL;
}

void display_results(Player players[]) {
    printf("\nFinal Results:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d rolls: ", players[i].player_id);
        for (int j = 0; j < NUM_ROLLS; j++) {
            printf("%d ", players[i].dice_rolls[j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_PLAYERS];
    Player players[NUM_PLAYERS];

    // Initialize players
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].player_id = i + 1;
        for (int j = 0; j < NUM_ROLLS; j++) {
            players[i].dice_rolls[j] = 0; // Initialize rolls to 0
        }
    }

    // Create threads for each player
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_create(&threads[i], NULL, roll_dice, (void*)&players[i]);
    }

    // Join threads to ensure all rolls are complete
    for (int i = 0; i < NUM_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display the results
    display_results(players);

    return 0;
}