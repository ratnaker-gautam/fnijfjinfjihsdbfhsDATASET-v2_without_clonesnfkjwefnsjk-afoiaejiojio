//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];
int nextBoard[ROWS][COLS];

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i!= 0 || j!= 0) {
                if (board[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS] == ALIVE) {
                    count++;
                }
            }
        }
    }
    nextBoard[x][y] = count;
}

void updateBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int count = 0;
            if (board[i][j] == ALIVE) {
                countNeighbors(i, j);
                if (nextBoard[i][j] == 2 || nextBoard[i][j] == 3) {
                    nextBoard[i][j] = ALIVE;
                } else {
                    nextBoard[i][j] = DEAD;
                }
            } else {
                countNeighbors(i, j);
                if (nextBoard[i][j] == 3) {
                    nextBoard[i][j] = ALIVE;
                }
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = nextBoard[i][j];
        }
    }
}

int main() {
    initBoard();
    while (1) {
        printBoard();
        updateBoard();
        system("clear");
        usleep(100000);
    }
    return 0;
}