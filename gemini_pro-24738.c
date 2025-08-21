//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_NUMBERS 75

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the bingo board
    int board[NUM_ROWS][NUM_COLS];
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board[i][j] = 0;
        }
    }

    // Generate the bingo numbers
    int numbers[NUM_NUMBERS];
    for (int i = 0; i < NUM_NUMBERS; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle the bingo numbers
    for (int i = 0; i < NUM_NUMBERS; i++) {
        int j = rand() % NUM_NUMBERS;
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Play the game of bingo
    int gameOver = 0;
    while (!gameOver) {
        // Draw a number
        int number = numbers[rand() % NUM_NUMBERS];

        // Mark the number on the board
        for (int i = 0; i < NUM_ROWS; i++) {
            for (int j = 0; j < NUM_COLS; j++) {
                if (board[i][j] == number) {
                    board[i][j] = -1;
                }
            }
        }

        // Check for a winner
        int winningRows = 0;
        int winningCols = 0;
        int winningDiagonals = 0;

        // Check for winning rows
        for (int i = 0; i < NUM_ROWS; i++) {
            int winningRow = 1;
            for (int j = 0; j < NUM_COLS; j++) {
                if (board[i][j] != -1) {
                    winningRow = 0;
                    break;
                }
            }
            if (winningRow) {
                winningRows++;
            }
        }

        // Check for winning columns
        for (int j = 0; j < NUM_COLS; j++) {
            int winningCol = 1;
            for (int i = 0; i < NUM_ROWS; i++) {
                if (board[i][j] != -1) {
                    winningCol = 0;
                    break;
                }
            }
            if (winningCol) {
                winningCols++;
            }
        }

        // Check for winning diagonals
        int winningDiagonal1 = 1;
        int winningDiagonal2 = 1;
        for (int i = 0; i < NUM_ROWS; i++) {
            if (board[i][i] != -1) {
                winningDiagonal1 = 0;
            }
            if (board[i][NUM_ROWS - i - 1] != -1) {
                winningDiagonal2 = 0;
            }
        }
        if (winningDiagonal1 || winningDiagonal2) {
            winningDiagonals++;
        }

        // Check if the game is over
        if (winningRows + winningCols + winningDiagonals >= 3) {
            gameOver = 1;
        }
    }

    // Print the winning board
    printf("Winning board:\n");
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (board[i][j] == -1) {
                printf("X ");
            } else {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }

    return 0;
}