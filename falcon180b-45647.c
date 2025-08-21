//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int board[SIZE][SIZE];
int num_filled;

void init_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void fill_random() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < 100; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (board[x][y] == 0) {
            board[x][y] = 1;
            num_filled++;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[x-1][y] == 1) count++;
    if (x < SIZE-1 && board[x+1][y] == 1) count++;
    if (y > 0 && board[x][y-1] == 1) count++;
    if (y < SIZE-1 && board[x][y+1] == 1) count++;
    return count;
}

void percolate() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 1) {
                int neighbors = check_neighbors(i, j);
                if (neighbors == 0) {
                    board[i][j] = 0;
                    num_filled--;
                }
            }
        }
    }
}

int main() {
    init_board();
    fill_random();
    int iterations = 0;
    while (num_filled > 0) {
        print_board();
        percolate();
        iterations++;
    }
    printf("Finished in %d iterations\n", iterations);
    return 0;
}