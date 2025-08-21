//Falcon-180B DATASET v1.0 Category: Educational ; Style: invasive
#include <stdio.h> 
#include <stdlib.h> 
#include <time.h> 
#include <math.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    int row;
    int col;
} Cell;

void init_maze(Cell maze[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            maze[i][j].row = i;
            maze[i][j].col = j;
        }
    }
}

void print_maze(Cell maze[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("(%d,%d) ", maze[i][j].row, maze[i][j].col);
        }
        printf("\n");
    }
}

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void generate_maze(Cell maze[MAX_ROWS][MAX_COLS]) {
    int i, j, k, x, y;
    Cell start_cell;

    start_cell.row = rand_int(0, MAX_ROWS - 1);
    start_cell.col = rand_int(0, MAX_COLS - 1);
    maze[start_cell.row][start_cell.col].row = -1;
    maze[start_cell.row][start_cell.col].col = -1;

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (i == start_cell.row || j == start_cell.col)
                continue;

            x = rand_int(0, 1);
            y = rand_int(0, 1);

            if (x == 0 && maze[i][j].row > start_cell.row)
                maze[i][j].row = start_cell.row;
            else if (y == 0 && maze[i][j].col > start_cell.col)
                maze[i][j].col = start_cell.col;
        }
    }
}

int main() {
    Cell maze[MAX_ROWS][MAX_COLS];
    int i, j;

    init_maze(maze);
    generate_maze(maze);
    print_maze(maze);

    return 0;
}