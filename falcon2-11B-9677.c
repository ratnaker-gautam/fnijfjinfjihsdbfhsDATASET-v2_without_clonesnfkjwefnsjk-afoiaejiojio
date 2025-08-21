//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: standalone
#include <stdio.h>

#define MAX_ROWS 50
#define MAX_COLS 50

void print_maze(int grid[MAX_ROWS][MAX_COLS], int visited[MAX_ROWS][MAX_COLS]);
void visit(int x, int y, int grid[MAX_ROWS][MAX_COLS], int visited[MAX_ROWS][MAX_COLS]);
void generate_maze(int grid[MAX_ROWS][MAX_COLS], int visited[MAX_ROWS][MAX_COLS]);

int main() {
    int grid[MAX_ROWS][MAX_COLS];
    int visited[MAX_ROWS][MAX_COLS];

    generate_maze(grid, visited);
    print_maze(grid, visited);

    return 0;
}

void generate_maze(int grid[MAX_ROWS][MAX_COLS], int visited[MAX_ROWS][MAX_COLS]) {
    int row = 0, col = 0;

    while (row < MAX_ROWS - 1 && col < MAX_COLS - 1) {
        visit(row, col, grid, visited);

        if (grid[row][col] == 0) {
            row++;
            col = 0;
        } else {
            col++;
        }
    }

    generate_maze(grid, visited);
}

void visit(int x, int y, int grid[MAX_ROWS][MAX_COLS], int visited[MAX_ROWS][MAX_COLS]) {
    int i, j;

    visited[x][y] = 1;

    if (x > 0)
        visit(x - 1, y, grid, visited);
    if (x < MAX_ROWS - 1)
        visit(x + 1, y, grid, visited);
    if (y > 0)
        visit(x, y - 1, grid, visited);
    if (y < MAX_COLS - 1)
        visit(x, y + 1, grid, visited);
}

void print_maze(int grid[MAX_ROWS][MAX_COLS], int visited[MAX_ROWS][MAX_COLS]) {
    int i, j;

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (visited[i][j] == 1)
                printf("X");
            else if (grid[i][j] == 1)
                printf("1");
            else
                printf("0");
        }
        printf("\n");
    }
}