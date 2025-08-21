//Falcon-180B DATASET v1.0 Category: Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void printBoard(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void generateBoard(int board[SIZE][SIZE]) {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

int countNeighbors(int board[SIZE][SIZE], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (i == -1 && j == -1) || (i == 1 && j == 1))
                continue;
            if (board[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE])
                count++;
        }
    }
    return count;
}

void nextGeneration(int board[SIZE][SIZE]) {
    int newBoard[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (neighbors == 3) {
                newBoard[i][j] = 1;
            } else if (neighbors < 2) {
                newBoard[i][j] = 0;
            } else if (neighbors > 3) {
                newBoard[i][j] = 0;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    int board[SIZE][SIZE];
    generateBoard(board);
    int iterations = 0;
    while (iterations < 100) {
        printBoard(board);
        iterations++;
        nextGeneration(board);
    }
    return 0;
}