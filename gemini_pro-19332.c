//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the table size and number of players
#define TABLE_SIZE 10
#define NUM_PLAYERS 4

// Define the dice rolling function
int rollDice() {
    return (rand() % 6) + 1;
}

// Define the player struct
typedef struct player {
    int position;
    int score;
} player_t;

// Define the game board
int board[TABLE_SIZE];

// Initialize the game board
void initBoard() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        board[i] = 0;
    }
}

// Print the game board
void printBoard() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("%d ", board[i]);
    }
    printf("\n");
}

// Move a player
void movePlayer(player_t *player, int spaces) {
    player->position = (player->position + spaces) % TABLE_SIZE;
}

// Check if a player has won
int checkWin(player_t *player) {
    return player->position == TABLE_SIZE - 1;
}

// Play the game
void playGame() {
    // Initialize the players
    player_t players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].position = 0;
        players[i].score = 0;
    }

    // Initialize the game board
    initBoard();

    // Play the game until a player wins
    while (1) {
        // Roll the dice for each player
        for (int i = 0; i < NUM_PLAYERS; i++) {
            int diceRoll = rollDice();
            movePlayer(&players[i], diceRoll);

            // Check if the player has won
            if (checkWin(&players[i])) {
                printf("Player %d wins!\n", i + 1);
                return;
            }
        }

        // Print the game board
        printBoard();
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    playGame();

    return 0;
}