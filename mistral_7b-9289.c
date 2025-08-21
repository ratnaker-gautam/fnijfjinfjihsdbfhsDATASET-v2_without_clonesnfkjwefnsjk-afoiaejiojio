//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 9
#define SIZE ((N + 2) * (N + 2))

int grid[N][N];
bool is_valid(int x, int y, int num);
void print_grid();
void solve_sudoku();

int main() {
    int i, j;
    bool success = false;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = rand() % 10 + 1;
        }
    }

    printf("Given Sudoku:\n");
    print_grid();

    solve_sudoku();

    printf("\nSolved Sudoku:\n");
    print_grid();

    return 0;
}

bool is_valid(int x, int y, int num) {
    int i;

    for (i = 0; i < N; i++) {
        if (grid[x][i] == num || grid[i][y] == num)
            return false;
    }

    int box_x = x / 3 * 3;
    int box_y = y / 3 * 3;

    for (i = box_x; i < box_x + 3; i++) {
        for (int j = box_y; j < box_y + 3; j++) {
            if (grid[i][j] == num)
                return false;
        }
    }

    return true;
}

void print_grid() {
    int i, j;

    for (i = 0; i < N + 2; i++) {
        for (j = 0; j < N + 2; j++) {
            if (i < N) {
                if (j < N)
                    printf("%d ", grid[i][j]);
                else
                    printf("| ");
            } else {
                if (j == N)
                    printf("\n");
                else
                    printf("--");
            }
        }
    }
}

void solve_sudoku() {
    int i, j, k;
    bool found;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                for (k = 1; k <= 9; k++) {
                    if (is_valid(i, j, k)) {
                        grid[i][j] = k;
                        if (i == N - 1 && j == N - 1) {
                            found = true;
                            break;
                        }
                        solve_sudoku();
                        if (found)
                            break;
                        grid[i][j] = 0;
                    }
                }

                if (found)
                    break;
            }

            if (found)
                break;
        }

        if (found)
            break;
    }
}