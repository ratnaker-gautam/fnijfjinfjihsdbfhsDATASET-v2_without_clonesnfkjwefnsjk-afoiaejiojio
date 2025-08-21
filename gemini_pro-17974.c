//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75
#define BINGO_CALLS 25

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a bingo card
    int bingo_card[BINGO_SIZE][BINGO_SIZE];
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            bingo_card[i][j] = 0;
        }
    }

    // Generate random numbers for the bingo card
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            int number = rand() % BINGO_NUMBERS + 1;
            while (bingo_card[i][j] != 0) {
                number = rand() % BINGO_NUMBERS + 1;
            }
            bingo_card[i][j] = number;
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

    // Generate random numbers for the bingo calls
    int bingo_calls[BINGO_CALLS];
    for (int i = 0; i < BINGO_CALLS; i++) {
        bingo_calls[i] = rand() % BINGO_NUMBERS + 1;
    }

    // Print the bingo calls
    printf("Bingo calls:\n");
    for (int i = 0; i < BINGO_CALLS; i++) {
        printf("%d ", bingo_calls[i]);
    }
    printf("\n");

    // Play the bingo game
    int bingo = 0;
    for (int i = 0; i < BINGO_CALLS; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            for (int k = 0; k < BINGO_SIZE; k++) {
                if (bingo_card[j][k] == bingo_calls[i]) {
                    bingo_card[j][k] = -1;
                }
            }
        }

        // Check for a bingo
        for (int j = 0; j < BINGO_SIZE; j++) {
            int row_bingo = 1;
            int column_bingo = 1;
            int diagonal_bingo = 1;
            for (int k = 0; k < BINGO_SIZE; k++) {
                row_bingo &= (bingo_card[j][k] == -1);
                column_bingo &= (bingo_card[k][j] == -1);
                diagonal_bingo &= (bingo_card[k][k] == -1);
            }
            bingo |= row_bingo || column_bingo || diagonal_bingo;
        }

        // Print the bingo card
        printf("Bingo card:\n");
        for (int j = 0; j < BINGO_SIZE; j++) {
            for (int k = 0; k < BINGO_SIZE; k++) {
                printf("%d ", bingo_card[j][k]);
            }
            printf("\n");
        }

        // Check for a winner
        if (bingo) {
            printf("Bingo!\n");
            break;
        }
    }

    // Print the final bingo card
    printf("Final bingo card:\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    return 0;
}