//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_NUMBERS 75

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the bingo card
    int bingoCard[NUM_ROWS][NUM_COLS];
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            bingoCard[i][j] = -1;
        }
    }

    // Fill the bingo card with random numbers
    int numbersDrawn[NUM_NUMBERS];
    for (int i = 0; i < NUM_NUMBERS; i++) {
        numbersDrawn[i] = -1;
    }
    int numNumbersDrawn = 0;
    while (numNumbersDrawn < NUM_NUMBERS) {
        int number = rand() % NUM_NUMBERS + 1;
        if (numbersDrawn[number - 1] == -1) {
            numbersDrawn[number - 1] = number;
            numNumbersDrawn++;
        }
    }

    int numRowsCompleted = 0;
    int numColsCompleted = 0;
    int numDiagonalsCompleted = 0;

    // Start the game
    while (numRowsCompleted < NUM_ROWS && numColsCompleted < NUM_COLS && numDiagonalsCompleted < 2) {
        // Draw a number
        int number = rand() % NUM_NUMBERS + 1;

        // Check if the number has already been drawn
        if (numbersDrawn[number - 1] == -1) {
            continue;
        }

        // Mark the number on the bingo card
        for (int i = 0; i < NUM_ROWS; i++) {
            for (int j = 0; j < NUM_COLS; j++) {
                if (bingoCard[i][j] == number) {
                    bingoCard[i][j] = 0;
                }
            }
        }

        // Check if any rows, columns, or diagonals have been completed
        for (int i = 0; i < NUM_ROWS; i++) {
            int rowCompleted = 1;
            for (int j = 0; j < NUM_COLS; j++) {
                if (bingoCard[i][j] != 0) {
                    rowCompleted = 0;
                    break;
                }
            }
            if (rowCompleted) {
                numRowsCompleted++;
            }
        }

        for (int j = 0; j < NUM_COLS; j++) {
            int colCompleted = 1;
            for (int i = 0; i < NUM_ROWS; i++) {
                if (bingoCard[i][j] != 0) {
                    colCompleted = 0;
                    break;
                }
            }
            if (colCompleted) {
                numColsCompleted++;
            }
        }

        int diagonalCompleted1 = 1;
        for (int i = 0; i < NUM_ROWS; i++) {
            if (bingoCard[i][i] != 0) {
                diagonalCompleted1 = 0;
                break;
            }
        }
        if (diagonalCompleted1) {
            numDiagonalsCompleted++;
        }

        int diagonalCompleted2 = 1;
        for (int i = 0; i < NUM_ROWS; i++) {
            if (bingoCard[i][NUM_ROWS - 1 - i] != 0) {
                diagonalCompleted2 = 0;
                break;
            }
        }
        if (diagonalCompleted2) {
            numDiagonalsCompleted++;
        }

        // Print the bingo card
        printf("Bingo Card:\n");
        for (int i = 0; i < NUM_ROWS; i++) {
            for (int j = 0; j < NUM_COLS; j++) {
                if (bingoCard[i][j] == -1) {
                    printf("  ");
                } else if (bingoCard[i][j] == 0) {
                    printf("X ");
                } else {
                    printf("%2d ", bingoCard[i][j]);
                }
            }
            printf("\n");
        }

        // Print the numbers drawn
        printf("Numbers Drawn:\n");
        for (int i = 0; i < NUM_NUMBERS; i++) {
            if (numbersDrawn[i] != -1) {
                printf("%d ", numbersDrawn[i]);
            }
        }
        printf("\n");
    }

    // Check if the player has won
    if (numRowsCompleted == NUM_ROWS || numColsCompleted == NUM_COLS || numDiagonalsCompleted == 2) {
        printf("Congratulations! You won!\n");
    } else {
        printf("Sorry, you lost.\n");
    }

    return 0;
}