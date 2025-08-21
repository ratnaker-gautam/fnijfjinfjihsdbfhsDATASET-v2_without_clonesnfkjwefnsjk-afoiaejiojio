//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_BALLS 75

int main() {
    int bingoCards[ROWS][COLS];
    int balls[NUM_BALLS];
    int i, j, k, num, value;
    char letter;

    // Initialize bingo cards
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            bingoCards[i][j] = 0;
        }
    }

    // Initialize balls
    srand(time(NULL));
    for (k = 0; k < NUM_BALLS; k++) {
        num = rand() % 75 + 1;
        while (num == 0 || num == 8 || num == 15 || num == 22 || num == 29 || num == 36 || num == 43 || num == 50 || num == 57 || num == 64 || num == 71 || num == 75) {
            num = rand() % 75 + 1;
        }
        balls[k] = num;
    }

    // Print initial bingo cards
    printf("Initial Bingo Cards:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf(" %d", bingoCards[i][j]);
        }
        printf("\n");
    }

    // Call balls
    printf("\nCalling Balls:\n");
    for (k = 0; k < NUM_BALLS; k++) {
        printf("%d ", balls[k]);
    }
    printf("\n");

    // Check for winners
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (bingoCards[i][j] == 0) {
                letter = 'A' + (i * COLS + j + 1);
                printf("Ball %c matches an empty square!\n", letter);
            } else {
                value = bingoCards[i][j];
                letter = 'A' + (i * COLS + j + 1);
                printf("Ball %c matches %d!\n", letter, value);
            }
        }
    }

    return 0;
}