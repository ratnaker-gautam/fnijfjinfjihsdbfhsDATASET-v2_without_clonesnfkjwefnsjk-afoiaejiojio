//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_BALLS 75

int main() {
    int bingoCard[ROWS][COLS];
    int calledBalls[NUM_BALLS];
    int numCalledBalls = 0;
    int numPlayers = 1;
    int playerWins = 0;
    int i, j, k;
    time_t seed;
    srand(time(&seed));

    // Initialize the bingo card with random numbers
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            bingoCard[i][j] = rand() % 15 + 1;
        }
    }

    // Call out the balls
    for (i = 0; i < NUM_BALLS; i++) {
        calledBalls[i] = rand() % 15 + 1;
        printf("%d ", calledBalls[i]);
    }
    printf("\n");

    // Check for winners
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS - 4; j++) {
            for (k = 0; k < 5; k++) {
                if (bingoCard[i][j + k] == calledBalls[numCalledBalls]) {
                    numCalledBalls++;
                } else {
                    break;
                }
            }
            if (numCalledBalls == 5) {
                playerWins = 1;
                break;
            }
        }
        if (playerWins) {
            break;
        }
    }

    if (playerWins) {
        printf("Player %d wins!\n", numPlayers);
    } else {
        printf("No winners.\n");
    }

    return 0;
}