//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_BALLS 75

int main() {
    int bingo_card[ROWS][COLS];
    int called_balls[NUM_BALLS];
    int i, j, k;
    int num_called_balls = 0;
    int player_won = 0;

    // Initialize the bingo card with random numbers
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            bingo_card[i][j] = rand() % 15 + 1;
        }
    }

    // Print the initial bingo card
    printf("Initial bingo card:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    // Simulate calling the balls
    for (k = 0; k < NUM_BALLS; k++) {
        int ball = rand() % 15 + 1;
        called_balls[k] = ball;
        printf("Ball %d: %d\n", k+1, ball);

        // Check if the ball is on the player's card
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (bingo_card[i][j] == ball) {
                    bingo_card[i][j] = 0;
                    num_called_balls++;
                }
            }
        }

        // Check if the player has won
        if (num_called_balls == 5) {
            player_won = 1;
            break;
        }
    }

    // Print the final bingo card
    printf("\nFinal bingo card:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (bingo_card[i][j]!= 0) {
                printf("%d ", bingo_card[i][j]);
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }

    // Print the result
    if (player_won) {
        printf("Congratulations! You won!\n");
    } else {
        printf("Sorry, you didn't win this time.\n");
    }

    return 0;
}