//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 24

int main() {
    srand(time(NULL));
    int bingoCards[MAX_ROWS][MAX_COLS];
    int numbers[MAX_NUMBERS];
    int i, j, k;

    // Initialize bingo cards with random numbers
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            bingoCards[i][j] = rand() % 75 + 1;
        }
    }

    // Print bingo cards
    printf("Bingo Cards:\n");
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", bingoCards[i][j]);
        }
        printf("\n");
    }

    // Shuffle numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 75 + 1;
    }

    // Call numbers
    printf("\nCalling numbers...\n");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
        for (j = 0; j < MAX_ROWS; j++) {
            for (k = 0; k < MAX_COLS; k++) {
                if (bingoCards[j][k] == numbers[i]) {
                    bingoCards[j][k] = -1;
                }
            }
        }
    }

    // Check for winners
    int winner = 0;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (bingoCards[i][j]!= -1) {
                winner = 1;
                break;
            }
        }
        if (winner) {
            break;
        }
    }

    // Print results
    if (winner) {
        printf("\nWe have a winner!\n");
    } else {
        printf("\nNo winners.\n");
    }

    return 0;
}