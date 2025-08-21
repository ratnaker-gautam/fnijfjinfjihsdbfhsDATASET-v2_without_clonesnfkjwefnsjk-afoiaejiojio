//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBORS 8

int board[ROWS][COLS];
int next_board[ROWS][COLS];

void init_board() {
    int x, y;
    for(x = 0; x < ROWS; x++) {
        for(y = 0; y < COLS; y++) {
            board[x][y] = rand() % 2;
        }
    }
}

void print_board() {
    int x, y;
    for(x = 0; x < ROWS; x++) {
        for(y = 0; y < COLS; y++) {
            if(board[x][y] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void count_neighbors(int x, int y) {
    int count = 0;
    int nx, ny;

    for(ny = -1; ny <= 1; ny++) {
        for(nx = -1; nx <= 1; nx++) {
            if(nx == 0 && ny == 0)
                continue;

            int n_x = x + nx;
            int n_y = y + ny;

            if(n_x < 0 || n_x >= ROWS || n_y < 0 || n_y >= COLS)
                continue;

            if(board[n_x][n_y] == 1) {
                count++;
            }
        }
    }

    next_board[x][y] = (count == 2 || count == 3)? 1 : 0;
}

void next_generation() {
    int x, y;
    for(x = 0; x < ROWS; x++) {
        for(y = 0; y < COLS; y++) {
            count_neighbors(x, y);
        }
    }

    for(x = 0; x < ROWS; x++) {
        for(y = 0; y < COLS; y++) {
            board[x][y] = next_board[x][y];
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();

    int running = 1;
    while(running) {
        print_board();
        next_generation();
        printf("\nPress any key to continue...\n");
        fflush(stdin);
        getchar();
    }

    return 0;
}