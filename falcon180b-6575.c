//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define HEIGHT 30
#define WIDTH 80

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

void nextGeneration(int board[HEIGHT][WIDTH]) {
    int newBoard[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = 0;

            if (i > 0 && board[i-1][j] == 1) aliveNeighbors++;
            if (i < HEIGHT - 1 && board[i+1][j] == 1) aliveNeighbors++;
            if (j > 0 && board[i][j-1] == 1) aliveNeighbors++;
            if (j < WIDTH - 1 && board[i][j+1] == 1) aliveNeighbors++;

            if (board[i][j] == 1 && (aliveNeighbors < 2 || aliveNeighbors > 3)) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && aliveNeighbors == 3) {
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

    while (1) {
        system("clear");
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}