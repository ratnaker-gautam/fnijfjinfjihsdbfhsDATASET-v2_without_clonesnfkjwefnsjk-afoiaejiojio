//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 20

int board[MAX_ROWS][MAX_COLS];
int num_occupied;

void init_board() {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int row, int col) {
    int count = 0;
    if (row > 0 && board[row-1][col] == 1) {
        count++;
    }
    if (col > 0 && board[row][col-1] == 1) {
        count++;
    }
    if (row < MAX_ROWS-1 && board[row+1][col] == 1) {
        count++;
    }
    if (col < MAX_COLS-1 && board[row][col+1] == 1) {
        count++;
    }
    return count;
}

void check_percolation() {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (board[i][j] == 1 && check_neighbors(i, j) == 0) {
                board[i][j] = 0;
                num_occupied--;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_board();
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (rand() % 2 == 0) {
                board[i][j] = 1;
                num_occupied++;
            }
        }
    }
    printf("Initial Board:\n");
    print_board();
    while (num_occupied > 0) {
        check_percolation();
        printf("Board after percolation:\n");
        print_board();
    }
    return 0;
}