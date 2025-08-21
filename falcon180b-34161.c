//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 500
#define DROPS 1000
#define WIDTH 80
#define HEIGHT 25

int board[HEIGHT][WIDTH];
int drops[DROPS];

void init_board(void) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            board[i][j] = -1;
        }
    }
}

void init_drops(void) {
    int i;
    for (i = 0; i < DROPS; ++i) {
        drops[i] = rand() % HEIGHT;
    }
}

void draw_board(void) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            if (board[i][j] == -1) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int is_valid_drop(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return 0;
    }
    return 1;
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (board[x - 1][y] == -1) {
        ++count;
    }
    if (board[x + 1][y] == -1) {
        ++count;
    }
    if (board[x][y - 1] == -1) {
        ++count;
    }
    if (board[x][y + 1] == -1) {
        ++count;
    }
    return count;
}

void percolate_drop(int x, int y) {
    int dx, dy;
    if (y > 0 && board[x][y - 1] == -1) {
        dy = -1;
    } else if (y < HEIGHT - 1 && board[x][y + 1] == -1) {
        dy = 1;
    } else {
        return;
    }
    while (is_valid_drop(x, y + dy)) {
        board[x][y + dy] = -1;
        ++y;
    }
}

int main(void) {
    srand(time(NULL));
    init_board();
    init_drops();
    int i;
    for (i = 0; i < DROPS; ++i) {
        int x = drops[i];
        int y = rand() % HEIGHT;
        while (!is_valid_drop(x, y)) {
            y = rand() % HEIGHT;
        }
        board[x][y] = i + 1;
        percolate_drop(x, y);
    }
    draw_board();
    return 0;
}