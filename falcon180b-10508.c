//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 100

int board[SIZE][SIZE]; //the board
int n; //number of nodes
int count = 0; //number of iterations
int threshold = 10; //threshold for percolation

void initBoard() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void generateRandomBoard() {
    srand(time(NULL));
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

int getNeighbors(int x, int y) {
    int count = 0;
    if(x > 0 && board[x-1][y] == 1) count++;
    if(x < SIZE - 1 && board[x+1][y] == 1) count++;
    if(y > 0 && board[x][y-1] == 1) count++;
    if(y < SIZE - 1 && board[x][y+1] == 1) count++;
    return count;
}

void percolate() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(board[i][j] == 0) {
                int neighbors = getNeighbors(i, j);
                if(neighbors == 3) {
                    board[i][j] = 1;
                    count++;
                }
            }
        }
    }
}

int main() {
    initBoard();
    generateRandomBoard();
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    percolate();
    printf("\n");
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}