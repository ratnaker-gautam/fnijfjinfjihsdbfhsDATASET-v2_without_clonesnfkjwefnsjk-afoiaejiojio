//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_GUESSES 10

// Structure to store player information
typedef struct {
    char name[20];
    int guesses;
    int correct;
} player_t;

// Function to print the current state of the game
void print_state(player_t *players, int num_players) {
    printf("--- Current State ---\n");
    for (int i = 0; i < num_players; i++) {
        printf("Player %d: %s (%d correct, %d guesses)\n", i + 1, players[i].name, players[i].correct, players[i].guesses);
    }
}

// Function to handle player input and update the game state
void handle_input(player_t *players, int num_players) {
    for (int i = 0; i < num_players; i++) {
        printf("Player %d: Enter your guess (1-100): ", i + 1);
        scanf("%d", &players[i].guesses);
        // Check if the player has guessed correctly
        if (players[i].guesses == (int)rand() % 100 + 1) {
            players[i].correct++;
            printf("Player %d: Correct! You have %d correct guesses.\n", i + 1, players[i].correct);
        } else {
            printf("Player %d: Incorrect. You have %d correct guesses.\n", i + 1, players[i].correct);
        }
    }
}

// Function to generate a random number and update the game state
void update_game_state(player_t *players, int num_players) {
    int random_num = (int)rand() % 100 + 1;
    for (int i = 0; i < num_players; i++) {
        if (players[i].guesses == 0) {
            players[i].guesses = 1;
            players[i].correct = 0;
        }
        // Check if the player has already guessed the correct number
        if (players[i].guesses == random_num) {
            players[i].correct++;
            printf("Player %d: Correct! You have %d correct guesses.\n", i + 1, players[i].correct);
        }
    }
}

int main() {
    // Initialize game state
    player_t players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "Player ");
        players[i].guesses = 0;
        players[i].correct = 0;
    }

    // Main game loop
    while (1) {
        // Print current state of the game
        print_state(players, MAX_PLAYERS);

        // Handle player input and update game state
        handle_input(players, MAX_PLAYERS);

        // Update game state with a random number
        update_game_state(players, MAX_PLAYERS);

        // Check if all players have guessed the correct number
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (players[i].guesses == 0) {
                break;
            }
        }
        if (all_players_correct(players, MAX_PLAYERS)) {
            printf("All players have guessed correctly! Game over!\n");
            break;
        }
    }

    return 0;
}

// Function to check if all players have guessed the correct number
int all_players_correct(player_t *players, int num_players) {
    for (int i = 0; i < num_players; i++) {
        if (players[i].guesses != 1) {
            return 0;
        }
    }
    return 1;
}