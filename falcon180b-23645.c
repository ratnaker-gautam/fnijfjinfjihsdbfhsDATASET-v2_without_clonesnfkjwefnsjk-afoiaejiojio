//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

char maze[ROWS][COLS];
int start_row, start_col, end_row, end_col;

void generate_maze(void)
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
    start_row = rand() % ROWS;
    start_col = rand() % COLS;
    end_row = rand() % ROWS;
    end_col = rand() % COLS;
    maze[start_row][start_col] = 'S';
    maze[end_row][end_col] = 'E';
}

void print_maze(void)
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void solve_maze(int row, int col)
{
    int dirs[4] = { 0, 1, 0, -1 };
    int i;
    for (i = 0; i < 4; i++) {
        int new_row = row + dirs[i];
        int new_col = col + dirs[i + 1];
        if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && maze[new_row][new_col] == '#') {
            maze[row][col] = (i + 2) % 4 + '0';
            solve_maze(new_row, new_col);
        }
    }
}

int main(void)
{
    srand(time(NULL));
    generate_maze();
    print_maze();
    solve_maze(start_row, start_col);
    print_maze();
    return 0;
}