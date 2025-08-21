//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define BOARD_SIZE ROWS * COLS

int board[BOARD_SIZE];

void drawBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i * COLS + j]);
        }
        printf("\n");
    }
}

void initBoard() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i * COLS + j] = rand() % 10;
        }
    }
}

void move(int x, int y) {
    int val;
    if (x >= 0 && x < ROWS && y >= 0 && y < COLS) {
        val = board[x * COLS + y];
        board[x * COLS + y] = 0;
        if (val == 0) {
            printf("Invalid move!\n");
        } else {
            int i, j;
            for (i = 0; i < ROWS; i++) {
                for (j = 0; j < COLS; j++) {
                    if (board[i * COLS + j] == val) {
                        board[i * COLS + j] = 0;
                    }
                }
            }
        }
    } else {
        printf("Invalid move!\n");
    }
}

int checkWin() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i * COLS + j]!= 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    initBoard();
    int x, y;
    while (1) {
        drawBoard();
        printf("Enter your move (row col): ");
        scanf("%d %d", &x, &y);
        move(x, y);
        if (checkWin()) {
            printf("You win!\n");
            break;
        }
    }
    return 0;
}