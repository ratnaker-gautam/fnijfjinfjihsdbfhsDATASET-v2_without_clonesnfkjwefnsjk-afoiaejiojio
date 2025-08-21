//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define NEIGHBORS 8

int board[SIZE][SIZE];

void initBoard() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    int i, j;
    for(i = -1; i <= 1; i++) {
        for(j = -1; j <= 1; j++) {
            if((i!= 0 || j!= 0) && (x + i >= 0 && x + i < SIZE && y + j >= 0 && y + j < SIZE)) {
                count += board[x + i][y + j];
            }
        }
    }
    return count;
}

void nextGeneration() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(i, j);
            if(neighbors == 3 || (neighbors == 2 && board[i][j] == 1)) {
                board[i][j] = 1;
            } else if(neighbors > 3) {
                board[i][j] = 0;
            } else {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(0));
    initBoard();
    int generation = 0;
    while(1) {
        printBoard();
        printf("Generation %d\n", generation++);
        nextGeneration();
        getchar();
    }
    return 0;
}