//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 100

int board[SIZE][SIZE];
int countNeighbors(int x, int y);
void updateBoard();
void printBoard();

int main() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
    while (1) {
        system("clear");
        printBoard();
        updateBoard();
        usleep(100000);
    }
    return 0;
}

int countNeighbors(int x, int y) {
    int count = 0;
    if (board[(x-1)/3][(y-1)/3])
        count++;
    if (board[(x+1)/3][(y-1)/3])
        count++;
    if (board[(x-1)/3][(y+1)/3])
        count++;
    if (board[(x+1)/3][(y+1)/3])
        count++;
    if (board[(x-1)/3][y/3])
        count++;
    if (board[(x+1)/3][y/3])
        count++;
    if (board[x/3][(y-1)/3])
        count++;
    if (board[x/3][(y+1)/3])
        count++;
    return count;
}

void updateBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int count = countNeighbors(i, j);
            if (board[i][j] == 1 && count < 2)
                board[i][j] = 0;
            else if (board[i][j] == 0 && count == 3)
                board[i][j] = 1;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1)
                printf("*");
            else
                printf(" ");
        }
        printf("\n");
    }
}