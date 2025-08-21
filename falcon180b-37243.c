//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

void initBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void drawBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int countNeighbors(int board[SIZE][SIZE], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE) {
                count += board[nx][ny];
            }
        }
    }
    return count;
}

void nextGeneration(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(board, i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    initBoard(board);
    drawBoard(board);
    while (1) {
        nextGeneration(board);
        drawBoard(board);
        char ch = getchar();
        if (ch == 'q') {
            break;
        }
    }
    return 0;
}