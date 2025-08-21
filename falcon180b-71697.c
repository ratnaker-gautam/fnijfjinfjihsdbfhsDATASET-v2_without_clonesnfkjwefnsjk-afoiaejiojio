//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define NEIGHBORS 9
#define ALIVE 1
#define DEAD 0

int board[ROWS][COLS];

void initialize() {
    srand(time(NULL));
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            board[i][j] = rand()%2;
        }
    }
}

void printBoard() {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for(int i=-1; i<=1; i++) {
        for(int j=-1; j<=1; j++) {
            if(i == 0 && j == 0) continue;
            int nx = x + i;
            int ny = y + j;
            if(nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS) {
                count += board[ny][nx];
            }
        }
    }
    return count;
}

void nextGeneration() {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            int neighbors = countNeighbors(i, j);
            if(board[i][j] == ALIVE) {
                if(neighbors < 2 || neighbors > 3) {
                    board[i][j] = DEAD;
                }
            }
            else if(board[i][j] == DEAD) {
                if(neighbors == 3) {
                    board[i][j] = ALIVE;
                }
            }
        }
    }
}

int main() {
    initialize();
    int gen = 0;
    while(1) {
        printBoard();
        nextGeneration();
        gen++;
        if(gen == 100) break;
        usleep(100000);
    }
    return 0;
}