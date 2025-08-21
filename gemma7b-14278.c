//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX_BALLS 10
#define MAX_COLUMNS 5

typedef struct Ball {
    char number;
    int column;
} Ball;

int main() {
    Ball balls[MAX_BALLS];
    int i, j, k, ball_count = 0, win_row = -1, win_col = -1, win_diag = -1;

    // Initialize balls
    for (i = 0; i < MAX_BALLS; i++) {
        balls[i].number = 'a' + i;
        balls[i].column = rand() % MAX_COLUMNS;
    }

    // Print balls
    printf("Balls:\n");
    for (i = 0; i < MAX_BALLS; i++) {
        printf("%c (%d) ", balls[i].number, balls[i].column);
    }

    // Check for win
    for (i = 0; i < MAX_BALLS; i++) {
        // Row win
        if (balls[i].column == balls[0].column && balls[i].number - balls[0].number == MAX_BALLS - 1) {
            win_row = balls[i].column;
            break;
        }

        // Column win
        if (balls[i].number - balls[0].number == MAX_BALLS - 1) {
            win_col = balls[i].number - balls[0].number;
            break;
        }

        // Diag win
        if (balls[i].column == balls[MAX_BALLS - 1].column && balls[i].number - balls[0].number == MAX_BALLS - 1) {
            win_diag = balls[i].number - balls[0].number;
            break;
        }
    }

    // Print winner
    if (win_row != -1) {
        printf("Winner: Row %d\n", win_row);
    } else if (win_col != -1) {
        printf("Winner: Column %d\n", win_col);
    } else if (win_diag != -1) {
        printf("Winner: Diagonal %d\n", win_diag);
    } else {
        printf("No winner\n");
    }

    return 0;
}