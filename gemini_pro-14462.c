//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_COLS 5
#define NUM_ROWS 5

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a 5x5 bingo card
    int card[NUM_ROWS][NUM_COLS];
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            card[i][j] = 0;
        }
    }

    // Generate random numbers for the bingo card
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            int number = rand() % 75 + 1;
            while (card[i][j] != 0) {
                number = rand() % 75 + 1;
            }
            card[i][j] = number;
        }
    }

    // Print the bingo card
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%2d ", card[i][j]);
        }
        printf("\n");
    }

    // Play the bingo game
    int called_numbers[75];
    for (int i = 0; i < 75; i++) {
        called_numbers[i] = 0;
    }

    int num_called = 0;
    while (num_called < 75) {
        // Generate a random number
        int number = rand() % 75 + 1;

        // Check if the number has already been called
        if (called_numbers[number] == 1) {
            continue;
        }

        // Mark the number as called
        called_numbers[number] = 1;

        // Check if the number is on the bingo card
        for (int i = 0; i < NUM_ROWS; i++) {
            for (int j = 0; j < NUM_COLS; j++) {
                if (card[i][j] == number) {
                    // Mark the number on the bingo card
                    card[i][j] = -1;

                    // Check if the player has won
                    int bingo = 1;
                    for (int k = 0; k < NUM_ROWS; k++) {
                        int row_bingo = 1;
                        for (int l = 0; l < NUM_COLS; l++) {
                            if (card[k][l] != -1) {
                                row_bingo = 0;
                            }
                        }
                        if (row_bingo == 1) {
                            bingo = 1;
                        }
                    }
                    for (int k = 0; k < NUM_COLS; k++) {
                        int col_bingo = 1;
                        for (int l = 0; l < NUM_ROWS; l++) {
                            if (card[l][k] != -1) {
                                col_bingo = 0;
                            }
                        }
                        if (col_bingo == 1) {
                            bingo = 1;
                        }
                    }
                    int diag_bingo = 1;
                    for (int k = 0; k < NUM_ROWS; k++) {
                        if (card[k][k] != -1) {
                            diag_bingo = 0;
                        }
                    }
                    if (diag_bingo == 1) {
                        bingo = 1;
                    }
                    int rev_diag_bingo = 1;
                    for (int k = 0; k < NUM_ROWS; k++) {
                        if (card[k][NUM_COLS - k - 1] != -1) {
                            rev_diag_bingo = 0;
                        }
                    }
                    if (rev_diag_bingo == 1) {
                        bingo = 1;
                    }

                    if (bingo == 1) {
                        printf("Bingo!\n");
                        return 0;
                    }
                }
            }
        }

        // Print the called numbers
        printf("Called numbers: ");
        for (int i = 0; i < 75; i++) {
            if (called_numbers[i] == 1) {
                printf("%2d ", i + 1);
            }
        }
        printf("\n");

        // Increment the number of called numbers
        num_called++;
    }

    // The player did not win
    printf("No winner.\n");
    return 0;
}