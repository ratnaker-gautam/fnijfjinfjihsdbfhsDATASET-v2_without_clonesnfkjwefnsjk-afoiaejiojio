//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int main() {
    int board[ROWS][COLS] = {0};
    int drops = 0;
    int x, y;
    int top, bottom, left, right;

    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                board[i][j] = 1;
            }
        }
    }

    printf("Percolation Simulator\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    while (drops < DROPS) {
        x = rand() % ROWS;
        y = rand() % COLS;

        if (board[x][y] == 0) {
            board[x][y] = 1;
            drops++;
        }
    }

    printf("\nSimulation complete!\n");

    return 0;
}