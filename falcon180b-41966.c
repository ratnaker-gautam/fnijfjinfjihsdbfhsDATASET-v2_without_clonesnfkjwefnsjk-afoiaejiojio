//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_TRIES 100000

int puzzle[MAX_SIZE][MAX_SIZE];
int solution[MAX_SIZE][MAX_SIZE];
int tries = 0;

void print_puzzle() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", puzzle[i][j]);
        }
        printf("\n");
    }
}

void print_solution() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", solution[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int row, int col, int num) {
    int i, j;

    for (i = 0; i < MAX_SIZE; i++) {
        if (puzzle[row][i] == num || puzzle[i][col] == num) {
            return 0;
        }
    }

    for (i = 0; i < MAX_SIZE; i += 3) {
        for (j = 0; j < MAX_SIZE; j += 3) {
            if (puzzle[i + row/3][j + col/3] == num) {
                return 0;
            }
        }
    }

    return 1;
}

void try_number(int row, int col, int num) {
    if (num > 9 ||!is_valid(row, col, num)) {
        return;
    }

    puzzle[row][col] = num;

    if (col == MAX_SIZE - 1) {
        col = 0;
        row++;
    } else {
        col++;
    }

    if (row == MAX_SIZE) {
        print_solution();
        exit(0);
    } else {
        try_number(row, col, num + 1);
    }
}

void solve_puzzle() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            puzzle[i][j] = rand() % 10;
        }
    }

    tries = 0;

    try_number(0, 0, 1);

    if (tries == MAX_TRIES) {
        printf("No solution found.\n");
    }
}

int main() {
    solve_puzzle();

    return 0;
}