//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int maze[ROWS][COLS];
int start_row, start_col, end_row, end_col;
int path[ROWS][COLS];
int path_length = 0;
int solution_found = 0;

void generate_maze()
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    start_row = rand() % ROWS;
    start_col = rand() % COLS;
    while (maze[start_row][start_col] == 1) {
        start_row = rand() % ROWS;
        start_col = rand() % COLS;
    }

    end_row = rand() % ROWS;
    end_col = rand() % COLS;
    while (maze[end_row][end_col] == 1) {
        end_row = rand() % ROWS;
        end_col = rand() % COLS;
    }

    maze[start_row][start_col] = 2;
    maze[end_row][end_col] = 3;
}

void print_maze()
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("X ");
            } else if (maze[i][j] == 2) {
                printf("S ");
            } else if (maze[i][j] == 3) {
                printf("E ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void find_path(int row, int col)
{
    int i, j;
    path[row][col] = 1;
    path_length++;

    if (row == end_row && col == end_col) {
        solution_found = 1;
        return;
    }

    if (row > 0 && maze[row - 1][col] == 0) {
        find_path(row - 1, col);
    }

    if (row < ROWS - 1 && maze[row + 1][col] == 0) {
        find_path(row + 1, col);
    }

    if (col > 0 && maze[row][col - 1] == 0) {
        find_path(row, col - 1);
    }

    if (col < COLS - 1 && maze[row][col + 1] == 0) {
        find_path(row, col + 1);
    }

    path[row][col] = 0;
}

int main()
{
    srand(time(NULL));
    generate_maze();
    print_maze();

    find_path(start_row, start_col);

    if (!solution_found) {
        printf("No solution found!\n");
    } else {
        printf("Solution found!\n");
        print_maze();
    }

    return 0;
}