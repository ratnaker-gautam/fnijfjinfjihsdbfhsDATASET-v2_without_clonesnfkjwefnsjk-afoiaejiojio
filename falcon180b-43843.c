//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000

int board[HEIGHT][WIDTH];
int drops;

void init_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[x-1][y] == 1) {
        count++;
    }
    if (x < HEIGHT-1 && board[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y-1] == 1) {
        count++;
    }
    if (y < WIDTH-1 && board[x][y+1] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return;
    }
    if (board[x][y] == 1) {
        board[x][y] = 2;
        if (count_neighbors(x, y) == 3) {
            board[x][y] = 3;
        }
    } else if (board[x][y] == 2) {
        if (count_neighbors(x, y) == 3) {
            board[x][y] = 3;
        }
    }
}

int main() {
    int i, x, y;
    srand(time(NULL));
    init_board();
    for (i = 0; i < DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (board[x][y] == 0) {
            board[x][y] = 1;
        }
    }
    print_board();
    for (i = 0; i < DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        percolate(x, y);
    }
    print_board();
    return 0;
}