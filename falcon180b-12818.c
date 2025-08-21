//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3
#define EMPTY '.'
#define FULL '*'
#define DROP 'O'

int main() {
    int board[HEIGHT][WIDTH];
    int i, j, k, count = 0;
    int x, y, nx, ny, dx, dy;
    int top = 0, bottom = HEIGHT - 1;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = EMPTY;
        }
    }

    for (i = 0; i < DROPS; i++) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;

        if (board[y][x] == EMPTY) {
            board[y][x] = FULL;
            count++;
        }
    }

    while (count < THRESHOLD) {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (board[i][j] == FULL) {
                    dx = 0;
                    dy = 0;

                    if (i > 0 && board[i - 1][j] == EMPTY) {
                        dx = 1;
                    }

                    if (i < HEIGHT - 1 && board[i + 1][j] == EMPTY) {
                        dy = 1;
                    }

                    if (j > 0 && board[i][j - 1] == EMPTY) {
                        dx = 1;
                    }

                    if (j < WIDTH - 1 && board[i][j + 1] == EMPTY) {
                        dy = 1;
                    }

                    if (dx && dy) {
                        nx = i + rand() % 2 - 1;
                        ny = j + rand() % 2 - 1;

                        if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                            if (board[nx][ny] == EMPTY) {
                                board[nx][ny] = FULL;
                                count++;
                            }
                        }
                    }
                }
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == FULL) {
                printf(DROP);
            } else {
                printf(EMPTY);
            }
        }
        printf("\n");
    }

    return 0;
}