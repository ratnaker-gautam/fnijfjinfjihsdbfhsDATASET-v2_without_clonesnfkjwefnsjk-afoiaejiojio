//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

void initBoard(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int board[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(y + i + HEIGHT) % HEIGHT][(x + j + WIDTH) % WIDTH]) {
                count++;
            }
        }
    }
    return count;
}

void nextGeneration(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[HEIGHT][WIDTH];
    initBoard(board);
    int iterations = 0;
    while (1) {
        printBoard(board);
        nextGeneration(board);
        iterations++;
        if (iterations == 100) {
            break;
        }
    }
    return 0;
}