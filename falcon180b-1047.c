//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define EMPTY 0
#define SOLVED 1
#define FAILED 2

int grid[SIZE][SIZE];
int solution[SIZE][SIZE];

void init() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void print_grid() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int valid(int row, int col, int num) {
    for(int i=0; i<SIZE; i++) {
        if(grid[row][i] == num)
            return 0;
    }
    for(int i=0; i<SIZE; i++) {
        if(grid[i][col] == num)
            return 0;
    }
    int box_row = (row/3)*3;
    int box_col = (col/3)*3;
    for(int i=box_row; i<box_row+3; i++) {
        for(int j=box_col; j<box_col+3; j++) {
            if(grid[i][j] == num)
                return 0;
        }
    }
    return 1;
}

void solve() {
    int count = 0;
    while(count < SIZE*SIZE) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        if(grid[row][col] == EMPTY) {
            for(int num=1; num<=SIZE; num++) {
                if(valid(row, col, num)) {
                    grid[row][col] = num;
                    count++;
                    break;
                }
            }
        }
    }
}

void copy_grid(int dest[SIZE][SIZE], int src[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            dest[i][j] = src[i][j];
        }
    }
}

void print_solution() {
    printf("Solution:\n");
    print_grid();
}

int main() {
    srand(time(NULL));
    init();
    solve();
    copy_grid(solution, grid);
    print_solution();
    return 0;
}