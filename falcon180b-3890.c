//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBORS 8

typedef struct {
    int x, y;
} Point;

void initBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void countNeighbors(int board[ROWS][COLS], int x, int y, int count[NEIGHBORS]) {
    count[0] = board[x - 1][y - 1];
    count[1] = board[x - 1][y];
    count[2] = board[x - 1][y + 1];
    count[3] = board[x][y - 1];
    count[4] = board[x][y + 1];
    count[5] = board[x + 1][y - 1];
    count[6] = board[x + 1][y];
    count[7] = board[x + 1][y + 1];
}

int nextGeneration(int board[ROWS][COLS]) {
    int newBoard[ROWS][COLS];
    initBoard(newBoard);

    for (int i = 1; i < ROWS - 1; i++) {
        for (int j = 1; j < COLS - 1; j++) {
            int count = 0;
            countNeighbors(board, i, j, count);

            if (board[i][j] == 1 && (count < 2 || count > 3)) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && count == 3) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }

    return 1;
}

int main() {
    srand(time(NULL));

    int board[ROWS][COLS];
    initBoard(board);

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                board[i][j] = 1;
            }
        }
    }

    int generation = 0;

    while (nextGeneration(board)) {
        printf("Generation %d:\n", generation++);
        printBoard(board);
        sleep(1);
    }

    return 0;
}