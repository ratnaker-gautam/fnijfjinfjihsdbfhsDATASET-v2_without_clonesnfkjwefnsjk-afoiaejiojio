//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define NUM_BINGO_NUMBERS 75

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the bingo board
    int bingo_board[BINGO_SIZE][BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            bingo_board[i][j] = 0;
        }
    }

    // Generate the bingo numbers
    int bingo_numbers[NUM_BINGO_NUMBERS];
    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        bingo_numbers[i] = i + 1;
    }

    // Shuffle the bingo numbers
    for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
        int r = rand() % NUM_BINGO_NUMBERS;
        int tmp = bingo_numbers[i];
        bingo_numbers[i] = bingo_numbers[r];
        bingo_numbers[r] = tmp;
    }

    // Fill the bingo board with the bingo numbers
    int bingo_number_index = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            bingo_board[i][j] = bingo_numbers[bingo_number_index];
            bingo_number_index++;
        }
    }

    // Print the bingo board
    printf("Bingo Board:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", bingo_board[i][j]);
        }
        printf("\n");
    }

    // Play the bingo game
    int bingo = 0;
    while (!bingo) {
        // Get a random bingo number
        int bingo_number = bingo_numbers[rand() % NUM_BINGO_NUMBERS];

        // Mark the bingo number on the bingo board
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingo_board[i][j] == bingo_number) {
                    bingo_board[i][j] = -1;
                }
            }
        }

        // Check if there is a bingo
        int bingo_row = 0;
        int bingo_col = 0;
        int bingo_diag_1 = 0;
        int bingo_diag_2 = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingo_board[i][j] == -1) {
                    bingo_row++;
                    bingo_col++;
                    if (i == j) {
                        bingo_diag_1++;
                    }
                    if (i + j == BINGO_SIZE - 1) {
                        bingo_diag_2++;
                    }
                }
            }
        }
        if (bingo_row == BINGO_SIZE || bingo_col == BINGO_SIZE || bingo_diag_1 == BINGO_SIZE || bingo_diag_2 == BINGO_SIZE) {
            bingo = 1;
        }

        // Print the bingo board
        printf("Bingo Board:\n");
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingo_board[i][j] == -1) {
                    printf("X ");
                } else {
                    printf("%d ", bingo_board[i][j]);
                }
            }
            printf("\n");
        }
    }

    // Print the winning message
    printf("Bingo!\n");

    return 0;
}