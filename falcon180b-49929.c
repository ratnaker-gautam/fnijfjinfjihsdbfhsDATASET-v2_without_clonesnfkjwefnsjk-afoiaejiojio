//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_DROPS 1000

int board[MAX_SIZE][MAX_SIZE];
int drops;

void initBoard() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void drawBoard() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int countAdjacentDrops(int x, int y) {
    int count = 0;
    if (x > 0 && board[x-1][y] == 1) {
        count++;
    }
    if (x < MAX_SIZE-1 && board[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y-1] == 1) {
        count++;
    }
    if (y < MAX_SIZE-1 && board[x][y+1] == 1) {
        count++;
    }
    return count;
}

int main() {
    srand(time(NULL));
    initBoard();

    int x, y;
    for (int i = 0; i < MAX_DROPS; i++) {
        x = rand() % MAX_SIZE;
        y = rand() % MAX_SIZE;
        if (board[x][y] == 0) {
            board[x][y] = 1;
            drops++;
        }
    }

    drawBoard();

    printf("Total drops: %d\n", drops);

    return 0;
}