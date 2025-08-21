//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define N_ITER 1000

int board[SIZE][SIZE]; //board to represent the percolation system
int count = 0; //count of how many sites are open

void init() {
    int i, j;
    srand(time(NULL));
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2; //randomly assign 0 or 1 to each site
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
                printf(" ");
            }
        }
        printf("\n");
    }
}

int checkNeighbors(int i, int j) {
    int count = 0;
    if(i > 0 && board[i-1][j] == 1) count++;
    if(i < SIZE-1 && board[i+1][j] == 1) count++;
    if(j > 0 && board[i][j-1] == 1) count++;
    if(j < SIZE-1 && board[i][j+1] == 1) count++;
    return count;
}

void percolate() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 1 && checkNeighbors(i, j) < 2) {
                board[i][j] = 0;
                count--;
            } else if(board[i][j] == 0 && checkNeighbors(i, j) >= 2) {
                board[i][j] = 1;
                count++;
            }
        }
    }
}

int main() {
    init();
    printBoard();
    int k;
    for(k = 0; k < N_ITER; k++) {
        percolate();
        printBoard();
        printf("Iteration %d: %d sites open\n", k+1, count);
        fflush(stdout);
    }
    return 0;
}