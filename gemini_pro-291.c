//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the number of players
#define NUM_PLAYERS 4

// Create a struct to represent a bingo card
typedef struct bingo_card {
    int numbers[CARD_SIZE][CARD_SIZE];
} bingo_card;

// Create a struct to represent a player
typedef struct player {
    bingo_card card;
    int score;
} player;

// Create a function to generate a random bingo card
bingo_card generate_card() {
    bingo_card card;

    // Generate a random number for each cell on the card
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card.numbers[i][j] = rand() % NUM_BALLS + 1;
        }
    }

    return card;
}

// Create a function to draw a random ball
int draw_ball() {
    return rand() % NUM_BALLS + 1;
}

// Create a function to check if a player has won
int check_win(player *player, int ball) {
    // Check each row and column for a match
    for (int i = 0; i < CARD_SIZE; i++) {
        int row_match = 1;
        int col_match = 1;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (player->card.numbers[i][j] != ball) {
                row_match = 0;
            }
            if (player->card.numbers[j][i] != ball) {
                col_match = 0;
            }
        }
        if (row_match || col_match) {
            return 1;
        }
    }

    // Check the diagonals for a match
    int diag1_match = 1;
    int diag2_match = 1;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (player->card.numbers[i][i] != ball) {
            diag1_match = 0;
        }
        if (player->card.numbers[i][CARD_SIZE - 1 - i] != ball) {
            diag2_match = 0;
        }
    }
    if (diag1_match || diag2_match) {
        return 1;
    }

    // No match found
    return 0;
}

// Create a function to play a game of bingo
void play_bingo() {
    // Create the players
    player players[NUM_PLAYERS];

    // Generate a bingo card for each player
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].card = generate_card();
    }

    // Draw balls until a player wins
    int ball;
    do {
        ball = draw_ball();

        // Check if each player has won
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (check_win(&players[i], ball)) {
                printf("Player %d has won!\n", i + 1);
                return;
            }
        }
    } while (ball != NUM_BALLS);

    // No winner found
    printf("No winner found.\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play a game of bingo
    play_bingo();

    return 0;
}