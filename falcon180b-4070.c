//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define SIZE 9
#define MAX_VALUE 9

int sudoku[SIZE][SIZE];
int solved[SIZE][SIZE];

void print_sudoku() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int row, int col, int num) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        if(solved[i][col] == num) {
            return 0;
        }
    }
    for(j = 0; j < SIZE; j++) {
        if(solved[row][j] == num) {
            return 0;
        }
    }
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for(i = box_row; i < box_row + 3; i++) {
        for(j = box_col; j < box_col + 3; j++) {
            if(solved[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void solve_sudoku() {
    int i, j, num;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(sudoku[i][j] == 0) {
                printf("Enter number for (%d,%d): ", i, j);
                scanf("%d", &num);
                if(!is_valid(i, j, num)) {
                    printf("Invalid input.\n");
                    exit(1);
                }
                sudoku[i][j] = num;
            }
        }
    }
    int row, col;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(sudoku[i][j] == 0) {
                row = i;
                col = j;
                break;
            }
        }
    }
    while(row < SIZE && col < SIZE) {
        int num = 1;
        while(is_valid(row, col, num)) {
            sudoku[row][col] = num;
            num++;
        }
        row++;
        col = 0;
        while(col < SIZE && sudoku[row][col]!= 0) {
            col++;
        }
    }
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            solved[i][j] = sudoku[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            sudoku[i][j] = rand() % MAX_VALUE + 1;
        }
    }
    printf("Unsolved Sudoku:\n");
    print_sudoku();
    solve_sudoku();
    printf("\nSolved Sudoku:\n");
    print_sudoku();
    return 0;
}