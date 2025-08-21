//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100
#define NEIGHBOR_COUNT 8

int board[SIZE][SIZE];

void initializeBoard() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void countNeighbors(int x, int y, int *count) {
    int i, j;
    for(i = -1; i <= 1; i++) {
        for(j = -1; j <= 1; j++) {
            if((i!= 0 || j!= 0) && board[x + i][y + j] == 1) {
                (*count)++;
            }
        }
    }
}

void nextGeneration() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            int count = 0;
            countNeighbors(i, j, &count);
            if(board[i][j] == 1 && (count < 2 || count > 3)) {
                board[i][j] = 0;
            } else if(board[i][j] == 0 && count == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    initializeBoard();
    int x, y;
    printf("Enter starting position (x, y): ");
    scanf("%d%d", &x, &y);
    board[x][y] = 1;
    int generation = 0;
    while(1) {
        printBoard();
        nextGeneration();
        generation++;
        if(generation >= 10) {
            break;
        }
    }
    return 0;
}