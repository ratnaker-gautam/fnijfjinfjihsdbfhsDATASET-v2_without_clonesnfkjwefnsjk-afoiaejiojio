//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 9
#define GRID_SIZE (SIZE * SIZE)

typedef struct _cell {
    int num;
    bool visited;
} cell;

cell grid[SIZE][SIZE];

void print_grid() {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            printf("%d", grid[i][j].num);
            if (j < SIZE - 1)
                printf(" | ");
            else
                printf("\n");
        }
    }
}

bool is_valid(int row, int col, int num) {
    for (int i = 0; i < SIZE; ++i) {
        if (grid[row][i].num == num || grid[i][col].num == num)
            return false;
    }

    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (int i = box_row; i < box_row + 3; ++i) {
        for (int j = box_col; j < box_col + 3; ++j) {
            if (grid[i][j].num == num)
                return false;
        }
    }

    return true;
}

bool solve_sudoku(int row, int col) {
    if (row >= SIZE)
        return true;

    if (col >= SIZE) {
        solve_sudoku(row + 1, 0);
        return true;
    }

    if (grid[row][col].num != 0) {
        if (solve_sudoku(row, col + 1))
            return true;
    } else {
        for (int num = 1; num <= SIZE; ++num) {
            if (is_valid(row, col, num)) {
                grid[row][col].num = num;
                if (solve_sudoku(row, col + 1))
                    return true;
                grid[row][col].num = 0;
            }
        }

        return false;
    }

    return false;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            grid[i][j].num = rand() % SIZE + 1;

    int row = 0, col = 0;
    while (!solve_sudoku(row, col)) {
        if (col >= SIZE) {
            row++;
            col = 0;
        }
        if (row >= SIZE) {
            puts("Unable to solve the puzzle.");
            return EXIT_FAILURE;
        }
        grid[row][col].num = rand() % SIZE + 1;
    }

    puts("Initial state:");
    print_grid();
    puts("\nSolved state:");
    solve_sudoku(0, 0);
    print_grid();

    return EXIT_SUCCESS;
}

// A cryptic dance of random numbers and boolean masks,
// the grid twirls and turns, seeking the elusive answer,
// until, at last, the puzzle unfurls, a beautiful pattern of logic.