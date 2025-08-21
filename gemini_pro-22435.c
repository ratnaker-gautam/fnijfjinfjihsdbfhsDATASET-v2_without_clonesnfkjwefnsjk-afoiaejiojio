//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a 5x5 bingo card
    int bingo_card[BINGO_SIZE][BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            bingo_card[i][j] = 0;
        }
    }

    // Generate random numbers for the bingo card
    int numbers[BINGO_NUMBERS];
    for (int i = 0; i < BINGO_NUMBERS; i++) {
        numbers[i] = i + 1;
    }
    for (int i = 0; i < BINGO_NUMBERS; i++) {
        int j = rand() % (BINGO_NUMBERS - i);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Fill the bingo card with random numbers
    int index = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            bingo_card[i][j] = numbers[index++];
        }
    }

    // Print the bingo card
    printf("Your bingo card:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    // Draw random numbers until someone wins
    int drawn_numbers[BINGO_NUMBERS];
    int num_drawn = 0;
    int winner = 0;
    while (!winner) {
        // Draw a random number
        int number = rand() % BINGO_NUMBERS + 1;
        drawn_numbers[num_drawn++] = number;

        // Check if the number is on the bingo card
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingo_card[i][j] == number) {
                    bingo_card[i][j] = -1;
                }
            }
        }

        // Check if someone has won
        for (int i = 0; i < BINGO_SIZE; i++) {
            // Check rows
            int row_win = 1;
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingo_card[i][j] != -1) {
                    row_win = 0;
                    break;
                }
            }
            if (row_win) {
                winner = 1;
                break;
            }

            // Check columns
            int column_win = 1;
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingo_card[j][i] != -1) {
                    column_win = 0;
                    break;
                }
            }
            if (column_win) {
                winner = 1;
                break;
            }

            // Check diagonals
            int diagonal_win1 = 1;
            int diagonal_win2 = 1;
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (bingo_card[j][j] != -1) {
                    diagonal_win1 = 0;
                }
                if (bingo_card[j][BINGO_SIZE - j - 1] != -1) {
                    diagonal_win2 = 0;
                }
            }
            if (diagonal_win1 || diagonal_win2) {
                winner = 1;
                break;
            }
        }
    }

    // Print the winning numbers
    printf("Winning numbers:\n");
    for (int i = 0; i < num_drawn; i++) {
        printf("%d ", drawn_numbers[i]);
    }
    printf("\n");

    return 0;
}