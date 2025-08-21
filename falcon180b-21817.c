//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define NUM_BALLS 75

int main() {
    int board[MAX_ROWS][MAX_COLS] = {0};
    int i, j, k, found, ball;
    char letter;

    srand(time(NULL));
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j] = (i + j) % 15 + 1;
        }
    }

    for (k = 0; k < NUM_BALLS; k++) {
        i = rand() % MAX_ROWS;
        j = rand() % MAX_COLS;
        ball = (i + j) % 15 + 1;

        if (board[i][j] == ball) {
            found = 1;
        } else {
            found = 0;
        }

        while (!found) {
            i = rand() % MAX_ROWS;
            j = rand() % MAX_COLS;
            ball = (i + j) % 15 + 1;

            if (board[i][j] == ball) {
                found = 1;
            }
        }

        board[i][j] = ball;
        printf("Ball %d placed at (%d, %d)\n", k + 1, i, j);
    }

    printf("\n\n");
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}