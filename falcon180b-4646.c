//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int board[SIZE][SIZE] = {0};
int num_filled = 0;

void init_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void display_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[x-1][y] == 1) {
        count++;
    }
    if (x < SIZE-1 && board[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y-1] == 1) {
        count++;
    }
    if (y < SIZE-1 && board[x][y+1] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    if (check_neighbors(x, y) == 0) {
        board[x][y] = 0;
        num_filled--;
    }
}

void add_water(int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == 0) {
        board[x][y] = 1;
        num_filled++;
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int x, y;
    for (int i = 0; i < 10; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        add_water(x, y);
    }
    display_board();
    while (num_filled > 0) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        percolate(x, y);
    }
    printf("All water has percolated.\n");
    return 0;
}