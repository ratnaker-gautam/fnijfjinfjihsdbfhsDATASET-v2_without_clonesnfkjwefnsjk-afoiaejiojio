//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define MAX_ITER 1000

int board[SIZE][SIZE] = {0};
int solution[SIZE][SIZE] = {0};

void init_board() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void copy_board(int dest[SIZE][SIZE], int src[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            dest[i][j] = src[i][j];
        }
    }
}

int is_valid(int row, int col, int num) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        if(board[i][col] == num) {
            return 0;
        }
    }
    for(j = 0; j < SIZE; j++) {
        if(board[row][j] == num) {
            return 0;
        }
    }
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for(i = box_row; i < box_row + 3; i++) {
        for(j = box_col; j < box_col + 3; j++) {
            if(board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void solve_sudoku() {
    int i, j, num, count = 0;
    srand(time(NULL));
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 0) {
                num = rand() % 9 + 1;
                while(!is_valid(i, j, num)) {
                    num = rand() % 9 + 1;
                }
                board[i][j] = num;
                count++;
            }
        }
    }
    while(count < SIZE * SIZE - 81) {
        i = rand() % SIZE;
        j = rand() % SIZE;
        if(board[i][j] == 0) {
            num = rand() % 9 + 1;
            while(!is_valid(i, j, num)) {
                num = rand() % 9 + 1;
            }
            board[i][j] = num;
            count++;
        }
    }
}

int main() {
    init_board();
    solve_sudoku();
    print_board();
    return 0;
}