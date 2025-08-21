//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMS 75

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the bingo card
    int bingo_card[BINGO_SIZE][BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            bingo_card[i][j] = 0;
        }
    }

    // Fill the bingo card with random numbers
    int numbers_left = BINGO_NUMS;
    while (numbers_left > 0) {
        // Generate a random number
        int number = rand() % BINGO_NUMS + 1;

        // Check if the number is already on the bingo card
        int found = 0;
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingo_card[i][j] == number) {
                    found = 1;
                    break;
                }
            }
        }

        // If the number is not already on the bingo card, add it to the card
        if (!found) {
            // Find an empty spot on the bingo card
            int found_spot = 0;
            for (int i = 0; i < BINGO_SIZE; i++) {
                for (int j = 0; j < BINGO_SIZE; j++) {
                    if (bingo_card[i][j] == 0) {
                        bingo_card[i][j] = number;
                        found_spot = 1;
                        break;
                    }
                }
            }

            // If a spot was found, decrement the number of numbers left
            if (found_spot) {
                numbers_left--;
            }
        }
    }

    // Print the bingo card
    printf("Bingo card:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    // Play the bingo game
    int called_numbers[BINGO_NUMS];
    for (int i = 0; i < BINGO_NUMS; i++) {
        called_numbers[i] = 0;
    }

    int bingo = 0;
    while (!bingo) {
        // Generate a random number
        int number = rand() % BINGO_NUMS + 1;

        // Check if the number has already been called
        int found = 0;
        for (int i = 0; i < BINGO_NUMS; i++) {
            if (called_numbers[i] == number) {
                found = 1;
                break;
            }
        }

        // If the number has not already been called, mark it as called
        if (!found) {
            called_numbers[number - 1] = 1;

            // Check if the bingo card has bingo
            int bingo_row = 0;
            int bingo_col = 0;
            int bingo_diag1 = 0;
            int bingo_diag2 = 0;
            for (int i = 0; i < BINGO_SIZE; i++) {
                int row_count = 0;
                int col_count = 0;
                for (int j = 0; j < BINGO_SIZE; j++) {
                    if (bingo_card[i][j] == number) {
                        row_count++;
                    }
                    if (bingo_card[j][i] == number) {
                        col_count++;
                    }
                    if (bingo_card[i][j] == number && i == j) {
                        bingo_diag1++;
                    }
                    if (bingo_card[i][j] == number && i + j == BINGO_SIZE - 1) {
                        bingo_diag2++;
                    }
                }
                if (row_count == BINGO_SIZE) {
                    bingo_row = 1;
                }
                if (col_count == BINGO_SIZE) {
                    bingo_col = 1;
                }
            }
            if (bingo_diag1 == BINGO_SIZE || bingo_diag2 == BINGO_SIZE) {
                bingo = 1;
            }
        }
    }

    // Print the winning bingo card
    printf("Winning bingo card:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    return 0;
}