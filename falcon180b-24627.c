//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int board[SIZE][SIZE] = {0};

void initBoard() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void drawBoard() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    if(x > 0 && board[x-1][y] == 1) count++;
    if(x < SIZE-1 && board[x+1][y] == 1) count++;
    if(y > 0 && board[x][y-1] == 1) count++;
    if(y < SIZE-1 && board[x][y+1] == 1) count++;
    if(x > 0 && y > 0 && board[x-1][y-1] == 1) count++;
    if(x < SIZE-1 && y > 0 && board[x+1][y-1] == 1) count++;
    if(x > 0 && y < SIZE-1 && board[x-1][y+1] == 1) count++;
    if(x < SIZE-1 && y < SIZE-1 && board[x+1][y+1] == 1) count++;
    return count;
}

void nextGeneration() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(i, j);
            if(board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if(board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    drawBoard();
    int generation = 0;
    while(1) {
        nextGeneration();
        drawBoard();
        printf("Generation %d\n", generation++);
        if(generation == 10) break;
        usleep(500000);
    }
    return 0;
}