//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 15

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int called_numbers[BINGO_SIZE * BINGO_SIZE];
    int called_count;
} bingo_card;

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a new bingo card
    bingo_card card;

    // Generate the numbers for the bingo card
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card.numbers[i][j] = rand() % BINGO_NUMBERS + 1;
        }
    }

    // Print the bingo card
    printf("Your bingo card:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", card.numbers[i][j]);
        }
        printf("\n");
    }

    // Draw the numbers for the bingo game
    while (card.called_count < BINGO_SIZE * BINGO_SIZE) {
        int number = rand() % BINGO_NUMBERS + 1;

        // Check if the number has already been called
        int found = 0;
        for (int i = 0; i < card.called_count; i++) {
            if (card.called_numbers[i] == number) {
                found = 1;
                break;
            }
        }

        // If the number has not been called, add it to the called numbers list and mark it on the bingo card
        if (!found) {
            card.called_numbers[card.called_count++] = number;
            for (int i = 0; i < BINGO_SIZE; i++) {
                for (int j = 0; j < BINGO_SIZE; j++) {
                    if (card.numbers[i][j] == number) {
                        card.numbers[i][j] = -1;
                    }
                }
            }
        }
    }

    // Check if the player has won
    int won = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        int row_count = 0;
        int column_count = 0;
        int diagonal_count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            row_count += (card.numbers[i][j] == -1);
            column_count += (card.numbers[j][i] == -1);
            diagonal_count += (card.numbers[i][j] == -1 && i == j);
        }
        won &= (row_count == BINGO_SIZE || column_count == BINGO_SIZE || diagonal_count == BINGO_SIZE);
    }

    // Print the result
    if (won) {
        printf("You won!\n");
    } else {
        printf("You lost.\n");
    }

    return 0;
}