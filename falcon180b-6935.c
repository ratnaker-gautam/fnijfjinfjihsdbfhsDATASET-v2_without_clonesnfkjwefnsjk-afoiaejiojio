//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Function to generate a random maze of given dimensions
void generate_maze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Ensure there is always a path from top to bottom
    maze[0][0] = '.';
    maze[ROWS - 1][COLS - 1] = '.';
}

// Function to print the maze
void print_maze(const char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find a path through the maze using depth-first search
void find_path(char maze[ROWS][COLS], int x, int y) {
    int dir[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int nx, ny, k;

    maze[y][x] = '*';

    for (k = 0; k < 4; k++) {
        nx = x + dir[k][0];
        ny = y + dir[k][1];

        if (nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS && maze[ny][nx] == '.') {
            find_path(maze, nx, ny);
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);
    print_maze(maze);

    find_path(maze, 0, 0);

    return 0;
}