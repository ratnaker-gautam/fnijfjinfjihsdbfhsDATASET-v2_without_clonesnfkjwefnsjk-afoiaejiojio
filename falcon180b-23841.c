//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 500

int board[HEIGHT][WIDTH];
int drops_left;

void init_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    board[y][x] = 1;
    drops_left--;
}

int check_neighbors(int x, int y) {
    int neighbors = 0;

    if (x > 0 && board[y][x - 1] == 1) {
        neighbors++;
    }

    if (x < WIDTH - 1 && board[y][x + 1] == 1) {
        neighbors++;
    }

    if (y > 0 && board[y - 1][x] == 1) {
        neighbors++;
    }

    if (y < HEIGHT - 1 && board[y + 1][x] == 1) {
        neighbors++;
    }

    return neighbors;
}

int main() {
    srand(time(NULL));
    init_board();
    drops_left = DROPS;

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (board[y][x] == 0) {
            add_drop(x, y);
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}