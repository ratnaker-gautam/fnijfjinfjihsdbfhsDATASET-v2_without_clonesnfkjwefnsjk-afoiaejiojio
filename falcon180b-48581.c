//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 20
#define COL 40
#define GENERATION 50
#define POPULATION 100

int board[ROW][COL];
int nextBoard[ROW][COL];
int count = 0;

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            int neighbors = 0;
            if (i > 0) {
                if (board[i-1][j] == 1) {
                    neighbors++;
                }
            }
            if (i < ROW-1) {
                if (board[i+1][j] == 1) {
                    neighbors++;
                }
            }
            if (j > 0) {
                if (board[i][j-1] == 1) {
                    neighbors++;
                }
            }
            if (j < COL-1) {
                if (board[i][j+1] == 1) {
                    neighbors++;
                }
            }
            if (neighbors == 2 || neighbors == 3) {
                nextBoard[i][j] = 1;
            } else if (neighbors == 3) {
                nextBoard[i][j] = 1;
            } else {
                nextBoard[i][j] = 0;
            }
        }
    }
}

void copyBoard(int board[ROW][COL], int board2[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            board2[i][j] = board[i][j];
        }
    }
}

int main() {
    initBoard();
    printf("Initial Board:\n");
    printBoard();
    for (int i = 0; i < GENERATION; i++) {
        nextGeneration();
        copyBoard(board, nextBoard);
        printf("Generation %d:\n", i+1);
        printBoard();
    }
    return 0;
}