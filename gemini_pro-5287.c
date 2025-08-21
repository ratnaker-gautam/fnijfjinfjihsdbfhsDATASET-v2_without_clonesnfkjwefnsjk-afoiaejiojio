//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the dimensions of the bingo card
#define NUM_ROWS 5
#define NUM_COLS 5

// Define the range of numbers that can appear on the bingo card
#define MIN_NUM 1
#define MAX_NUM 75

// Define the number of players
#define NUM_PLAYERS 4

// Define the maximum number of turns
#define MAX_TURNS 100

// Create a struct to represent a bingo card
typedef struct bingo_card {
    int numbers[NUM_ROWS][NUM_COLS];
    int marked[NUM_ROWS][NUM_COLS];
} bingo_card;

// Create a struct to represent a player
typedef struct player {
    bingo_card card;
    int score;
} player;

// Create an array of players
player players[NUM_PLAYERS];

// Initialize the bingo card
void init_card(bingo_card *card) {
    // Generate a random number for each cell on the card
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            card->numbers[i][j] = rand() % (MAX_NUM - MIN_NUM + 1) + MIN_NUM;
        }
    }

    // Mark all cells as unmarked
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            card->marked[i][j] = 0;
        }
    }
}

// Print the bingo card
void print_card(bingo_card *card) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Check if a number is on the bingo card
int check_number(bingo_card *card, int number) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (card->numbers[i][j] == number) {
                return 1;
            }
        }
    }

    return 0;
}

// Mark a number on the bingo card
void mark_number(bingo_card *card, int number) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Check if the bingo card has won
int check_win(bingo_card *card) {
    // Check rows
    for (int i = 0; i < NUM_ROWS; i++) {
        int count = 0;
        for (int j = 0; j < NUM_COLS; j++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == NUM_COLS) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < NUM_COLS; j++) {
        int count = 0;
        for (int i = 0; i < NUM_ROWS; i++) {
            if (card->marked[i][j]) {
                count++;
            }
        }
        if (count == NUM_ROWS) {
            return 1;
        }
    }

    // Check diagonals
    int count = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (i == j && card->marked[i][j]) {
                count++;
            }
        }
    }
    if (count == NUM_ROWS) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (i + j == NUM_ROWS - 1 && card->marked[i][j]) {
                count++;
            }
        }
    }
    if (count == NUM_ROWS) {
        return 1;
    }

    return 0;
}

// Play the bingo game
void play_game() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the bingo cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        init_card(&players[i].card);
    }

    // Draw numbers until a winner is declared
    int turn = 0;
    int number;
    while (turn < MAX_TURNS) {
        // Draw a random number
        number = rand() % (MAX_NUM - MIN_NUM + 1) + MIN_NUM;

        // Print the drawn number
        printf("Drawn number: %d\n", number);

        // Check each player's card for the drawn number
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (check_number(&players[i].card, number)) {
                // Mark the number on the player's card
                mark_number(&players[i].card, number);

                // Check if the player has won
                if (check_win(&players[i].card)) {
                    // Print the winning player's name
                    printf("Player %d wins!\n", i + 1);

                    // Exit the game loop
                    break;
                }
            }
        }

        // Increment the turn count
        turn++;
    }

    // Print a message if no winner is declared
    if (turn == MAX_TURNS) {
        printf("No winner after %d turns.\n", MAX_TURNS);
    }
}

// Main function
int main() {
    // Play the bingo game
    play_game();

    return 0;
}