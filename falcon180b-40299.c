//Falcon-180B DATASET v1.0 Category: Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MIN 1
#define MAX 100

void generate_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % (MAX - MIN + 1) + MIN;
        }
    }
}

void print_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int grid[SIZE][SIZE];
    generate_grid(grid);

    int sum = 0;
    int max_row_sum = 0;
    int max_col_sum = 0;

    for (int i = 0; i < SIZE; i++) {
        int row_sum = 0;
        for (int j = 0; j < SIZE; j++) {
            row_sum += grid[i][j];
            sum += grid[i][j];
        }
        if (row_sum > max_row_sum) {
            max_row_sum = row_sum;
        }
    }

    for (int j = 0; j < SIZE; j++) {
        int col_sum = 0;
        for (int i = 0; i < SIZE; i++) {
            col_sum += grid[i][j];
            sum += grid[i][j];
        }
        if (col_sum > max_col_sum) {
            max_col_sum = col_sum;
        }
    }

    printf("Grid:\n");
    print_grid(grid);

    printf("\nSum: %d\n", sum);
    printf("Max row sum: %d\n", max_row_sum);
    printf("Max col sum: %d\n", max_col_sum);

    return 0;
}