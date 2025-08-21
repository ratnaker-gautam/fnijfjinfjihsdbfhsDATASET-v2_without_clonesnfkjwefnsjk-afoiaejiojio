//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define NEIGHBOURS 8
#define ALIVE 1
#define DEAD 0
#define BORDER 0

int board[HEIGHT][WIDTH];

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == ALIVE) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countNeighbours(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && ny >= 0 && nx < HEIGHT && ny < WIDTH && board[nx][ny] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void nextGeneration() {
    int newBoard[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int count = countNeighbours(i, j);
            if (board[i][j] == ALIVE) {
                if (count < 2 || count > 3) {
                    newBoard[i][j] = DEAD;
                } else {
                    newBoard[i][j] = ALIVE;
                }
            } else {
                if (count == 3) {
                    newBoard[i][j] = ALIVE;
                } else {
                    newBoard[i][j] = DEAD;
                }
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
    initBoard();
    int generation = 0;
    while (1) {
        printBoard();
        nextGeneration();
        generation++;
        if (generation == 500) {
            break;
        }
    }
    return 0;
}