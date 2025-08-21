//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

int sudoku[SIZE][SIZE] = { 0 };

void print_sudoku() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

void generate_sudoku() {
    int i, j, k;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            sudoku[i][j] = rand() % 9 + 1;
        }
    }
}

void solve_sudoku() {
    int i, j, k, l, n;
    int count = 0;
    int row[SIZE] = { 0 };
    int col[SIZE] = { 0 };
    int box[3][3] = { { 0 }, { 0 }, { 0 } };

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (sudoku[i][j] == 0) {
                count++;
            }
        }
    }

    while (count > 0) {
        i = rand() % SIZE;
        j = rand() % SIZE;

        if (sudoku[i][j] == 0) {
            k = rand() % 9 + 1;

            if (k == 5) {
                k = 1;
            }

            sudoku[i][j] = k;

            row[i] += k;
            col[j] += k;

            l = i - i % 3;
            n = j - j % 3;

            box[l / 3][n / 3] += k;

            count--;
        }
    }
}

int main() {
    srand(time(NULL));

    generate_sudoku();

    printf("Original Sudoku:\n");
    print_sudoku();

    solve_sudoku();

    printf("\n\nSolved Sudoku:\n");
    print_sudoku();

    return 0;
}