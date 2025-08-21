//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 100
#define LIVE_CELL 1
#define DEAD_CELL 0

int main(int argc, char *argv[]) {
    int board[HEIGHT][WIDTH];
    int neighbours[HEIGHT][WIDTH];
    int i, j, k;
    int count = 0;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = (rand() % 2) + 1;
            neighbours[i][j] = 0;
        }
    }

    for (k = 0; k < 20; k++) {
        printf("Generation %d\n", k + 1);
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (board[i][j] == LIVE_CELL) {
                    neighbours[i][j] = 0;
                    for (int m = -1; m <= 1; m += 2) {
                        for (int n = -1; n <= 1; n += 2) {
                            if (i + m >= 0 && i + m < HEIGHT && j + n >= 0 && j + n < WIDTH) {
                                neighbours[i][j] += board[i + m][j + n];
                            }
                        }
                    }
                    if (neighbours[i][j] < 2 || neighbours[i][j] > 3) {
                        board[i][j] = DEAD_CELL;
                    } else {
                        board[i][j] = LIVE_CELL;
                    }
                    count += board[i][j] == LIVE_CELL;
                } else {
                    neighbours[i][j] = 0;
                    for (int m = -1; m <= 1; m += 2) {
                        for (int n = -1; n <= 1; n += 2) {
                            if (i + m >= 0 && i + m < HEIGHT && j + n >= 0 && j + n < WIDTH) {
                                neighbours[i][j] += board[i + m][j + n];
                            }
                        }
                    }
                    if (neighbours[i][j] == 3) {
                        board[i][j] = LIVE_CELL;
                    } else {
                        board[i][j] = DEAD_CELL;
                    }
                    count += board[i][j] == LIVE_CELL;
                }
            }
        }
    }

    printf("After 20 generations, we have %d live cells!\n", count);

    return 0;
}