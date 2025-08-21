//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define BOX_SIZE 3

int board[MAX_SIZE][MAX_SIZE];
int box[MAX_SIZE][MAX_SIZE];

int is_valid(int row, int col, int num) {
    for (int i = 0; i < col; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    for (int i = row; i < row + BOX_SIZE; i++) {
        for (int j = 0; j < col; j++) {
            if (box[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void fill_board() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    fill_board();
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            board[i][j] = rand() % MAX_SIZE + 1;
        }
    }
    print_board();
    return 0;
}