//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Function to generate a random maze
void generate_maze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = 'S';
    maze[ROWS - 1][COLS - 1] = 'E';
}

// Function to print the maze
void print_maze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is valid
int is_valid(int x, int y, int rows, int cols) {
    return x >= 0 && x < rows && y >= 0 && y < cols;
}

// Function to find the path using depth-first search algorithm
void dfs(char maze[ROWS][COLS], int x, int y, char path[ROWS][COLS]) {
    int i, j;
    path[x][y] = '*';

    // Check if we have reached the end
    if (maze[x][y] == 'E') {
        printf("Path found:\n");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("%c", path[i][j]);
            }
            printf("\n");
        }
        exit(0);
    }

    // Check neighboring cells
    if (is_valid(x + 1, y, ROWS, COLS) && maze[x + 1][y]!= '#') {
        dfs(maze, x + 1, y, path);
    }
    if (is_valid(x - 1, y, ROWS, COLS) && maze[x - 1][y]!= '#') {
        dfs(maze, x - 1, y, path);
    }
    if (is_valid(x, y + 1, ROWS, COLS) && maze[x][y + 1]!= '#') {
        dfs(maze, x, y + 1, path);
    }
    if (is_valid(x, y - 1, ROWS, COLS) && maze[x][y - 1]!= '#') {
        dfs(maze, x, y - 1, path);
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);

    char path[ROWS][COLS];
    dfs(maze, 0, 0, path);

    return 0;
}