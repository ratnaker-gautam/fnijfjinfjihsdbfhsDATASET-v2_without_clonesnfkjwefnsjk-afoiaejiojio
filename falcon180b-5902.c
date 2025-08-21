//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

int board[ROWS][COLS];

void initBoard() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    int i, j;
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            if(board[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int i, j, count;
    int newBoard[ROWS][COLS];
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            count = 0;
            if(i > 0 && board[i-1][j] == 1) {
                count++;
            }
            if(i < ROWS-1 && board[i+1][j] == 1) {
                count++;
            }
            if(j > 0 && board[i][j-1] == 1) {
                count++;
            }
            if(j < COLS-1 && board[i][j+1] == 1) {
                count++;
            }
            if(count == 3 || count == 4) {
                newBoard[i][j] = 1;
            } else if(count!= 0) {
                newBoard[i][j] = 0;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }
    for(i = 0; i < ROWS; i++) {
        for(j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    int generation = 0;
    while(1) {
        generation++;
        printBoard();
        nextGeneration();
        if(generation == 10) {
            break;
        }
    }
    return 0;
}