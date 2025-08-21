//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define NEIGHBOURS 8

void initBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void countNeighbours(int board[SIZE][SIZE], int x, int y, int count[NEIGHBOURS]) {
    int i, j;
    for (i = 0; i < NEIGHBOURS; i++) {
        count[i] = 0;
    }
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < SIZE) && (y + j >= 0 && y + j < SIZE)) {
                count[board[x + i][y + j]]++;
            }
        }
    }
}

void nextGeneration(int board[SIZE][SIZE]) {
    int i, j;
    int newBoard[SIZE][SIZE];
    memset(newBoard, 0, sizeof(newBoard));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int count = 0;
            countNeighbours(board, i, j, count);

            if (board[i][j] == 1) {
                if (count < 2) {
                    newBoard[i][j] = 0;
                } else if (count > 3) {
                    newBoard[i][j] = 0;
                } else {
                    newBoard[i][j] = 1;
                }
            } else {
                if (count == 3) {
                    newBoard[i][j] = 1;
                } else {
                    newBoard[i][j] = 0;
                }
            }
        }
    }

    memcpy(board, newBoard, sizeof(newBoard));
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    initBoard(board);

    while (1) {
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}