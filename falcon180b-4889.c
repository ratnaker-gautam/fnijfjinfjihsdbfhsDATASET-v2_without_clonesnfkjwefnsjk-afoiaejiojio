//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000

int board[SIZE][SIZE];
int drops;

void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int countAdjDrops(int x, int y) {
    int count = 0;
    if (x > 0 && board[x - 1][y] == 1) {
        count++;
    }
    if (x < SIZE - 1 && board[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y - 1] == 1) {
        count++;
    }
    if (y < SIZE - 1 && board[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }
    if (board[x][y] == 1) {
        drops--;
        board[x][y] = 0;
    }
}

void addDrop() {
    int x, y;
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (board[x][y] == 1);
    board[x][y] = 1;
    drops++;
}

int main() {
    srand(time(NULL));
    initBoard();
    for (int i = 0; i < DROPS; i++) {
        addDrop();
        printBoard();
        percolate(0, 0);
    }
    printf("Total drops: %d\n", drops);
    return 0;
}