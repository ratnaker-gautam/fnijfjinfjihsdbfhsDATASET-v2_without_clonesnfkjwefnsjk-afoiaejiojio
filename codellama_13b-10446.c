//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_GRID_SIZE 5
#define BINGO_CARD_SIZE 25

int main() {
    // Initialize the bingo grid and card
    int bingo_grid[BINGO_GRID_SIZE][BINGO_GRID_SIZE];
    int bingo_card[BINGO_CARD_SIZE];

    // Generate random numbers for the bingo grid
    srand(time(NULL));
    for (int i = 0; i < BINGO_GRID_SIZE; i++) {
        for (int j = 0; j < BINGO_GRID_SIZE; j++) {
            bingo_grid[i][j] = rand() % 100 + 1;
        }
    }

    // Print the bingo grid
    printf("Bingo Grid:\n");
    for (int i = 0; i < BINGO_GRID_SIZE; i++) {
        for (int j = 0; j < BINGO_GRID_SIZE; j++) {
            printf("%d ", bingo_grid[i][j]);
        }
        printf("\n");
    }

    // Generate random numbers for the bingo card
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        bingo_card[i] = rand() % 100 + 1;
    }

    // Print the bingo card
    printf("Bingo Card:\n");
    for (int i = 0; i < BINGO_CARD_SIZE; i++) {
        printf("%d ", bingo_card[i]);
    }
    printf("\n");

    // Check for bingo
    int bingo = 0;
    for (int i = 0; i < BINGO_GRID_SIZE; i++) {
        for (int j = 0; j < BINGO_GRID_SIZE; j++) {
            for (int k = 0; k < BINGO_CARD_SIZE; k++) {
                if (bingo_grid[i][j] == bingo_card[k]) {
                    bingo++;
                }
            }
        }
    }

    // Print the result
    if (bingo == BINGO_CARD_SIZE) {
        printf("You have won!\n");
    } else {
        printf("Sorry, you have not won.\n");
    }

    return 0;
}