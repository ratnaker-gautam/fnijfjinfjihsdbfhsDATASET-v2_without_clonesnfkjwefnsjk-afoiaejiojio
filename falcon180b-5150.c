//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void initBoard(int board[ROWS][COLS]) {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            if(board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration(int board[ROWS][COLS]) {
    int newBoard[ROWS][COLS];
    int i, j, k, count;

    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            count = 0;
            for(k = -1; k <= 1; k++) {
                if(i + k >= 0 && i + k < ROWS) {
                    if(j + k >= 0 && j + k < COLS) {
                        if(board[(i + k) / 2][(j + k) / 2] == 1) {
                            count++;
                        }
                    }
                }
            }
            if(count == 3 || count == 2 && board[i][j] == 1) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = 0;
            }
        }
    }

    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];
    initBoard(board);

    while(1) {
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}