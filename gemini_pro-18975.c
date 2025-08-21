//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 4
#define NUM_PAIRS 8

// Define the card struct
typedef struct {
    int value;
    int matched;
} card;

// Create the game board
card board[BOARD_SIZE][BOARD_SIZE];

// Initialize the game board
void init_board() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a list of all the possible values
    int values[NUM_PAIRS * 2];
    for (int i = 0; i < NUM_PAIRS; i++) {
        values[i] = i;
        values[i + NUM_PAIRS] = i;
    }

    // Shuffle the list of values
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int r = rand() % (NUM_PAIRS * 2);
        int temp = values[i];
        values[i] = values[r];
        values[r] = temp;
    }

    // Assign the values to the board
    int index = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].value = values[index];
            board[i][j].matched = 0;
            index++;
        }
    }
}

// Print the game board
void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].matched) {
                printf("  ");
            } else {
                printf("%2d ", board[i][j].value);
            }
        }
        printf("\n");
    }
}

// Get the player's input
void get_input(int *row, int *col) {
    printf("Enter the row and column of the card you want to flip (e.g. 0 0): ");
    scanf("%d %d", row, col);
}

// Flip a card
void flip_card(int row, int col) {
    board[row][col].matched = 1;
}

// Check if the game is over
int is_game_over() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (!board[i][j].matched) {
                return 0;
            }
        }
    }
    return 1;
}

// Play the game
void play_game() {
    int row1, col1, row2, col2;

    // Initialize the game board
    init_board();

    // Print the game board
    print_board();

    // Get the player's input
    get_input(&row1, &col1);

    // Flip the first card
    flip_card(row1, col1);

    // Print the game board
    print_board();

    // Get the player's input
    get_input(&row2, &col2);

    // Flip the second card
    flip_card(row2, col2);

    // Print the game board
    print_board();

    // Check if the cards match
    if (board[row1][col1].value == board[row2][col2].value) {
        printf("Match!\n");
    } else {
        printf("No match.\n");
    }

    // Check if the game is over
    if (is_game_over()) {
        printf("You win!\n");
    } else {
        // Play the game again
        play_game();
    }
}

int main() {
    // Play the game
    play_game();

    return 0;
}