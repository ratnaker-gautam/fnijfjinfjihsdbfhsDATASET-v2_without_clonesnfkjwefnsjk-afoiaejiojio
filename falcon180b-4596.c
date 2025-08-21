//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define DROP_RATE 0.5
#define DROP_SIZE 3

int board[BOARD_SIZE][BOARD_SIZE];
int top = 0;
int bottom = BOARD_SIZE - 1;

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void draw_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 1 && i > 0 && board[i-1][j] == 1) {
                board[i][j] = 0;
                board[i-1][j] = 0;
                bottom--;
            }
        }
    }
}

void drop() {
    int x = rand() % BOARD_SIZE;
    int y = BOARD_SIZE - 1;
    while (y > top && board[y][x] == 0) {
        y--;
    }
    if (y <= top) {
        board[y][x] = 1;
        top++;
    }
}

int main() {
    srand(time(NULL));
    init_board();
    while (1) {
        draw_board();
        drop();
        percolate();
        if (top == bottom) {
            printf("Game Over\n");
            break;
        }
    }
    return 0;
}