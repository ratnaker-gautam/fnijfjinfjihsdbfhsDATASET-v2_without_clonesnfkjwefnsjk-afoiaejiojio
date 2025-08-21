//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

// Structure to represent a roll
typedef struct {
    int num;
    int turn;
} roll_t;

// Global variable to store the current game state
roll_t game_state[ROWS][COLS];

// Function to roll a die and update the game state
void roll_die(int row, int col) {
    int die_roll = rand() % 6 + 1;
    game_state[row][col].num = die_roll;
    game_state[row][col].turn = (game_state[row][col].turn + 1) % 2;
}

// Function to print the game state
void print_game_state() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d", game_state[i][j].num);
            if (game_state[i][j].turn == 1) {
                printf(" (player 1)");
            } else {
                printf(" (player 2)");
            }
            printf("\n");
        }
    }
}

// Function to determine the winner
int determine_winner() {
    int max_roll = 0;
    int winner = -1;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (game_state[i][j].num > max_roll) {
                max_roll = game_state[i][j].num;
                winner = i * COLS + j;
            }
        }
    }

    return winner;
}

int main() {
    // Initialize the game state
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            game_state[i][j].num = 0;
            game_state[i][j].turn = 0;
        }
    }

    // Start the game loop
    while (1) {
        // Roll the dice for both players
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                roll_die(i, j);
            }
        }

        // Print the current game state
        print_game_state();

        // Determine the winner
        int winner = determine_winner();

        // Print the winner
        if (winner != -1) {
            printf("Player %d won!", winner);
        } else {
            printf("It's a tie!");
        }
    }

    return 0;
}