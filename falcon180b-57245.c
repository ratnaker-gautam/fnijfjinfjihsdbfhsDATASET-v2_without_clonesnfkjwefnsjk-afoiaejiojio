//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 20
#define COL 30
#define POPULATION 1000

int board[ROW][COL];

void initBoard() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (i == 0 && j == 1) || (i == 0 && j == -1) || (i == 1 && j == 0) || (i == -1 && j == 0))
                continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROW && ny >= 0 && ny < COL) {
                count += board[nx][ny];
            }
        }
    }
    return count;
}

void nextGeneration() {
    int i, j;
    for (i = 0; i < ROW; i++) {
        for (j = 0; j < COL; j++) {
            int neighbors = countNeighbors(i, j);
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    initBoard();
    int generation = 0;
    while (1) {
        printf("Generation %d\n", generation++);
        printBoard();
        nextGeneration();
        usleep(100000);
    }
    return 0;
}