//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: systematic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 50

int board[SIZE][SIZE];
int count = 0;

void initBoard() {
    srand(time(NULL));
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration() {
    int newBoard[SIZE][SIZE];
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            int aliveNeighbors = 0;
            if(i > 0 && board[i-1][j] == 1) {
                aliveNeighbors++;
            }
            if(i < SIZE-1 && board[i+1][j] == 1) {
                aliveNeighbors++;
            }
            if(j > 0 && board[i][j-1] == 1) {
                aliveNeighbors++;
            }
            if(j < SIZE-1 && board[i][j+1] == 1) {
                aliveNeighbors++;
            }
            if(aliveNeighbors == 3) {
                newBoard[i][j] = 1;
            } else if(aliveNeighbors == 2 && board[i][j] == 1) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = 0;
            }
        }
    }
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
    count++;
}

int main() {
    initBoard();
    printBoard();
    while(1) {
        nextGeneration();
        printf("\nGeneration %d:\n", count);
        printBoard();
        if(count == 100) {
            break;
        }
    }
    return 0;
}