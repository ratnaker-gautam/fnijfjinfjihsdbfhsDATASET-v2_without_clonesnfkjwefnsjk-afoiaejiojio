//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define NEIGHBOURS 8

int board[HEIGHT][WIDTH];
int nextBoard[HEIGHT][WIDTH];
int count = 0;

void initialiseBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbours(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (i + y) >= 0 && (i + y) < HEIGHT && (j + x) >= 0 && (j + x) < WIDTH) {
                count += board[i + y][j + x];
            }
        }
    }
    return count;
}

void nextGeneration() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbours = countNeighbours(j, i);
            if (board[i][j] == 1 && (neighbours < 2 || neighbours > 3)) {
                nextBoard[i][j] = 0;
            } else if (board[i][j] == 0 && neighbours == 3) {
                nextBoard[i][j] = 1;
            } else {
                nextBoard[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = nextBoard[i][j];
        }
    }
    count++;
}

int main() {
    srand(time(NULL));
    initialiseBoard();
    while (1) {
        printBoard();
        nextGeneration();
        usleep(100000);
    }
    return 0;
}