//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_DROPS 1000

int board[MAX_SIZE][MAX_SIZE];
int num_drops;
int num_connected;

void init_board() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= MAX_SIZE || y < 0 || y >= MAX_SIZE) {
        return;
    }
    if (board[x][y] == 0 && board[x + 1][y] == 1) {
        board[x][y] = 1;
        num_connected++;
    }
    if (board[x][y] == 0 && board[x - 1][y] == 1) {
        board[x][y] = 1;
        num_connected++;
    }
    if (board[x][y] == 0 && board[x][y + 1] == 1) {
        board[x][y] = 1;
        num_connected++;
    }
    if (board[x][y] == 0 && board[x][y - 1] == 1) {
        board[x][y] = 1;
        num_connected++;
    }
}

void drop() {
    int x, y;
    srand(time(NULL));
    x = rand() % MAX_SIZE;
    y = rand() % MAX_SIZE;
    if (board[x][y] == 0) {
        board[x][y] = 1;
        num_drops++;
        percolate(x, y);
    }
}

void print_board() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    init_board();
    srand(time(NULL));
    for (int i = 0; i < MAX_DROPS; i++) {
        drop();
    }
    printf("Number of drops: %d\n", num_drops);
    printf("Number of connected drops: %d\n", num_connected);
    print_board();
    return 0;
}