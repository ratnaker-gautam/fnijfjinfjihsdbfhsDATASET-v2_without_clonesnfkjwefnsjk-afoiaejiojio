//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define NUM_BALLS 75
#define WILD_BALL "WILD"

int main() {
    srand(time(0));
    char bingoCards[MAX_ROWS][MAX_COLS];
    char calledBalls[NUM_BALLS];
    int i, j, k;

    // Initialize bingo cards
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            bingoCards[i][j] = (char) (rand() % 26 + 'A');
        }
    }

    // Shuffle the bingo balls
    for (i = 0; i < NUM_BALLS; i++) {
        calledBalls[i] = (char) (rand() % 26 + 'A');
    }

    // Print the bingo cards
    printf("Bingo Cards:\n");
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%c ", bingoCards[i][j]);
        }
        printf("\n");
    }

    // Start the game
    printf("\nThe game begins...\n");
    for (i = 0; i < NUM_BALLS; i++) {
        printf("Ball %d: %c\n", i+1, calledBalls[i]);

        // Check for a winner
        for (j = 0; j < MAX_ROWS; j++) {
            for (k = 0; k < MAX_COLS; k++) {
                if (bingoCards[j][k] == calledBalls[i]) {
                    printf("We have a winner!\n");
                    return 0;
                }
            }
        }
    }

    // Game over
    printf("Game over. No winners.\n");
    return 0;
}