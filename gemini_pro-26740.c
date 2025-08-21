//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_NUMS 75
#define NUM_BINGO_COLS 5
#define NUM_BINGO_ROWS 5

// Bingo board struct
typedef struct {
    int numbers[NUM_BINGO_NUMS];
    int marked[NUM_BINGO_NUMS];
} BingoBoard;

// Function to initialize a bingo board
void init_bingo_board(BingoBoard *board) {
    int i;

    // Initialize the numbers array
    for (i = 0; i < NUM_BINGO_NUMS; i++) {
        board->numbers[i] = i + 1;
    }

    // Initialize the marked array
    for (i = 0; i < NUM_BINGO_NUMS; i++) {
        board->marked[i] = 0;
    }
}

// Function to print a bingo board
void print_bingo_board(BingoBoard *board) {
    int i, j;

    // Print the board
    for (i = 0; i < NUM_BINGO_ROWS; i++) {
        for (j = 0; j < NUM_BINGO_COLS; j++) {
            printf("%2d ", board->numbers[i * NUM_BINGO_COLS + j]);
        }
        printf("\n");
    }
}

// Function to mark a number on a bingo board
void mark_bingo_number(BingoBoard *board, int number) {
    int i;

    // Find the number in the board
    for (i = 0; i < NUM_BINGO_NUMS; i++) {
        if (board->numbers[i] == number) {
            // Mark the number as found
            board->marked[i] = 1;
            return;
        }
    }
}

// Function to check if a bingo board has won
int check_bingo_board(BingoBoard *board) {
    int i, j;
    int row_count, col_count;

    // Check each row
    for (i = 0; i < NUM_BINGO_ROWS; i++) {
        row_count = 0;
        for (j = 0; j < NUM_BINGO_COLS; j++) {
            if (board->marked[i * NUM_BINGO_COLS + j] == 1) {
                row_count++;
            }
        }
        if (row_count == NUM_BINGO_COLS) {
            return 1;
        }
    }

    // Check each column
    for (i = 0; i < NUM_BINGO_COLS; i++) {
        col_count = 0;
        for (j = 0; j < NUM_BINGO_ROWS; j++) {
            if (board->marked[j * NUM_BINGO_COLS + i] == 1) {
                col_count++;
            }
        }
        if (col_count == NUM_BINGO_ROWS) {
            return 1;
        }
    }

    // Check each diagonal
    if (board->marked[0] == 1 && board->marked[6] == 1 && board->marked[12] == 1 && board->marked[18] == 1 && board->marked[24] == 1) {
        return 1;
    }
    if (board->marked[4] == 1 && board->marked[8] == 1 && board->marked[12] == 1 && board->marked[16] == 1 && board->marked[20] == 1) {
        return 1;
    }

    // No bingo yet
    return 0;
}

// Function to play a game of bingo
void play_bingo() {
    BingoBoard board;
    int numbers[NUM_BINGO_NUMS];
    int i, j, number;

    // Initialize the game
    init_bingo_board(&board);

    // Generate the numbers
    for (i = 0; i < NUM_BINGO_NUMS; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle the numbers
    for (i = 0; i < NUM_BINGO_NUMS; i++) {
        j = rand() % NUM_BINGO_NUMS;
        number = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = number;
    }

    // Play the game
    for (i = 0; i < NUM_BINGO_NUMS; i++) {
        // Get the next number
        number = numbers[i];

        // Mark the number on the board
        mark_bingo_number(&board, number);

        // Print the board
        printf("Number %d called:\n", number);
        print_bingo_board(&board);

        // Check for a winner
        if (check_bingo_board(&board)) {
            printf("Bingo! You won!\n");
            break;
        }
    }

    // No winner
    if (i == NUM_BINGO_NUMS) {
        printf("No winner.\n");
    }
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Play a game of bingo
    play_bingo();

    return 0;
}