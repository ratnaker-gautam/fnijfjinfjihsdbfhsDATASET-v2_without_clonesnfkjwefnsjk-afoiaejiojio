//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 4
#define NUM_PAIRS 8

// Represents a single card on the board.
typedef struct Card {
    int value;
    int is_flipped;
} Card;

// Represents the entire game board.
typedef struct Board {
    Card cards[BOARD_SIZE][BOARD_SIZE];
} Board;

// Function to initialize the game board.
void init_board(Board *board) {
    // Create an array of all the card values.
    int values[NUM_PAIRS * 2];
    for (int i = 0; i < NUM_PAIRS; i++) {
        values[i] = i + 1;
        values[i + NUM_PAIRS] = i + 1;
    }

    // Shuffle the array of values.
    srand(time(NULL));
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int j = rand() % (NUM_PAIRS * 2);
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    // Assign the values to the cards on the board.
    int index = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->cards[i][j].value = values[index];
            board->cards[i][j].is_flipped = 0;
            index++;
        }
    }
}

// Function to print the game board.
void print_board(Board *board) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->cards[i][j].is_flipped) {
                printf("%d ", board->cards[i][j].value);
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
}

// Function to get the user's input.
void get_input(int *row, int *col) {
    printf("Enter the row and column of the card you want to flip (e.g. 1 2): ");
    scanf("%d %d", row, col);
}

// Function to check if the game is over.
int is_game_over(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (!board->cards[i][j].is_flipped) {
                return 0;
            }
        }
    }
    return 1;
}

// Main function.
int main() {
    // Initialize the game board.
    Board board;
    init_board(&board);

    // Print the welcome message.
    printf("Welcome to the Memory Game!\n");
    printf("Try to match all the pairs of cards.\n");

    // Main game loop.
    while (!is_game_over(&board)) {
        // Print the game board.
        print_board(&board);

        // Get the user's input.
        int row1, col1, row2, col2;
        get_input(&row1, &col1);
        get_input(&row2, &col2);

        // Flip the cards.
        board.cards[row1 - 1][col1 - 1].is_flipped = 1;
        board.cards[row2 - 1][col2 - 1].is_flipped = 1;

        // Check if the cards match.
        if (board.cards[row1 - 1][col1 - 1].value == board.cards[row2 - 1][col2 - 1].value) {
            printf("Match!\n");
        } else {
            printf("No match.\n");

            // Flip the cards back over.
            board.cards[row1 - 1][col1 - 1].is_flipped = 0;
            board.cards[row2 - 1][col2 - 1].is_flipped = 0;
        }
    }

    // Print the game over message.
    printf("Congratulations! You win!\n");

    return 0;
}