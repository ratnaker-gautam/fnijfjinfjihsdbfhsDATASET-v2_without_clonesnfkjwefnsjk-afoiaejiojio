//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define START_ROW 0
#define START_COL 0
#define END_ROW 9
#define END_COL 9
#define WALL_CHAR '#'
#define PATH_CHAR '.'
#define VISITED_CHAR '*'

void generate_maze(char maze[ROWS][COLS]) {
    int row, col, dir;
    srand(time(NULL));
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            maze[row][col] = WALL_CHAR;
        }
    }
    maze[START_ROW][START_COL] = PATH_CHAR;
    maze[END_ROW][END_COL] = PATH_CHAR;
    dir = rand() % 4;
    dfs(maze, START_ROW, START_COL, dir);
}

void dfs(char maze[ROWS][COLS], int row, int col, int dir) {
    int new_row, new_col;
    switch (dir) {
        case 0: // up
            new_row = row - 1;
            new_col = col;
            break;
        case 1: // right
            new_row = row;
            new_col = col + 1;
            break;
        case 2: // down
            new_row = row + 1;
            new_col = col;
            break;
        case 3: // left
            new_row = row;
            new_col = col - 1;
            break;
    }
    if (new_row >= 0 && new_row < ROWS && new_col >= 0 && new_col < COLS && maze[new_row][new_col] == WALL_CHAR) {
        maze[new_row][new_col] = PATH_CHAR;
        dfs(maze, new_row, new_col, rand() % 4);
    }
}

void print_maze(char maze[ROWS][COLS]) {
    int row, col;
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            printf("%c", maze[row][col]);
        }
        printf("\n");
    }
}

int main() {
    char maze[ROWS][COLS];
    generate_maze(maze);
    print_maze(maze);
    return 0;
}