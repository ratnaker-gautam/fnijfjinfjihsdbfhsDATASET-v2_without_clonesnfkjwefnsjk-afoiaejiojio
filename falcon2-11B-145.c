//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int board[100][100];
    int numCells = 100;
    int numNeighbors = 8;
    int numIterations = 10000;

    for (int i = 0; i < numCells; i++) {
        for (int j = 0; j < numCells; j++) {
            board[i][j] = 0;
        }
    }

    srand(time(NULL));

    for (int iteration = 0; iteration < numIterations; iteration++) {
        for (int i = 0; i < numCells; i++) {
            for (int j = 0; j < numCells; j++) {
                int numNeighbors = 0;

                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0)
                            continue;

                        int x = i + dx;
                        int y = j + dy;

                        if (x >= 0 && x < numCells && y >= 0 && y < numCells) {
                            if (board[x][y]) {
                                numNeighbors++;
                            }
                        }
                    }
                }

                if (rand() % 100 < numNeighbors / numNeighbors) {
                    board[i][j] = 1;
                }
            }
        }
    }

    for (int i = 0; i < numCells; i++) {
        for (int j = 0; j < numCells; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}