//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define BINGO_SIZE 75

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the bingo card
    int bingoCard[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            bingoCard[i][j] = 0;
        }
    }

    // Fill the bingo card with random numbers
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int number = rand() % BINGO_SIZE + 1;
            while (bingoCard[i][j] != 0) {
                number = rand() % BINGO_SIZE + 1;
            }
            bingoCard[i][j] = number;
        }
    }

    // Print the bingo card
    printf("Your bingo card:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", bingoCard[i][j]);
        }
        printf("\n");
    }

    // Generate the bingo numbers
    int bingoNumbers[BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE; i++) {
        bingoNumbers[i] = 0;
    }

    // Draw the bingo numbers
    for (int i = 0; i < BINGO_SIZE; i++) {
        int number = rand() % BINGO_SIZE + 1;
        while (bingoNumbers[number] != 0) {
            number = rand() % BINGO_SIZE + 1;
        }
        bingoNumbers[number] = 1;

        // Check for a winner
        int winner = 1;
        for (int j = 0; j < SIZE; j++) {
            if (bingoCard[0][j] != bingoNumbers[bingoCard[0][j]]) {
                winner = 0;
            }
        }
        for (int j = 0; j < SIZE; j++) {
            if (bingoCard[1][j] != bingoNumbers[bingoCard[1][j]]) {
                winner = 0;
            }
        }
        for (int j = 0; j < SIZE; j++) {
            if (bingoCard[2][j] != bingoNumbers[bingoCard[2][j]]) {
                winner = 0;
            }
        }
        for (int j = 0; j < SIZE; j++) {
            if (bingoCard[3][j] != bingoNumbers[bingoCard[3][j]]) {
                winner = 0;
            }
        }
        for (int j = 0; j < SIZE; j++) {
            if (bingoCard[4][j] != bingoNumbers[bingoCard[4][j]]) {
                winner = 0;
            }
        }

        // Print the winning message
        if (winner) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}