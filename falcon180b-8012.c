//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_ROWS 20
#define MAX_COLS 40
#define MAX_NEIGHBORS 8
#define ALIVE 1
#define DEAD 0

void createBoard(int board[MAX_ROWS][MAX_COLS]);
void printBoard(int board[MAX_ROWS][MAX_COLS]);
void countNeighbors(int board[MAX_ROWS][MAX_COLS], int row, int col, int neighbors[MAX_NEIGHBORS]);
void nextGeneration(int board[MAX_ROWS][MAX_COLS]);

int main() {
    int board[MAX_ROWS][MAX_COLS];
    int currentGeneration = 0;
    int maxGenerations = 100;

    srand(time(NULL));
    createBoard(board);

    while (currentGeneration < maxGenerations) {
        printBoard(board);
        nextGeneration(board);
        currentGeneration++;
    }

    return 0;
}

void createBoard(int board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void countNeighbors(int board[MAX_ROWS][MAX_COLS], int row, int col, int neighbors[MAX_NEIGHBORS]) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((row + i >= 0 && row + i < MAX_ROWS) && (col + j >= 0 && col + j < MAX_COLS)) {
                neighbors[count++] = board[row + i][col + j];
            }
        }
    }
}

void nextGeneration(int board[MAX_ROWS][MAX_COLS]) {
    int newBoard[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int aliveNeighbors = 0;
            countNeighbors(board, i, j, newBoard[i][j]);

            if (board[i][j] == ALIVE && (aliveNeighbors < 2 || aliveNeighbors > 3)) {
                newBoard[i][j] = DEAD;
            } else if (board[i][j] == DEAD && aliveNeighbors == 3) {
                newBoard[i][j] = ALIVE;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}