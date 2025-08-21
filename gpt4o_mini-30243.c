//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100
#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Position;

void printMaze(char maze[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int isSafe(char maze[MAX_SIZE][MAX_SIZE], int rows, int cols, int x, int y) {
    return (x >= 0 && x < rows && y >= 0 && y < cols && (maze[x][y] == PATH || maze[x][y] == END));
}

int solveMaze(char maze[MAX_SIZE][MAX_SIZE], int rows, int cols, int x, int y, Position path[MAX_SIZE * MAX_SIZE], int step) {
    if (maze[x][y] == END) {
        path[step].x = x;
        path[step].y = y;
        return 1;
    }

    if (isSafe(maze, rows, cols, x, y)) {
        path[step].x = x;
        path[step].y = y;
        maze[x][y] = '@'; // Mark the path

        if (solveMaze(maze, rows, cols, x + 1, y, path, step + 1) ||
            solveMaze(maze, rows, cols, x - 1, y, path, step + 1) ||
            solveMaze(maze, rows, cols, x, y + 1, path, step + 1) ||
            solveMaze(maze, rows, cols, x, y - 1, path, step + 1)) {
            return 1;
        }

        maze[x][y] = PATH; // Unmark the path (backtracking)
    }
    return 0;
}

void findRoute(char maze[MAX_SIZE][MAX_SIZE], int rows, int cols, Position start, Position end) {
    Position path[MAX_SIZE * MAX_SIZE]; // To store the path taken
    if (solveMaze(maze, rows, cols, start.x, start.y, path, 0)) {
        printf("Path found:\n");
        for (int i = 0; path[i].x != end.x || path[i].y != end.y; i++) {
            printf("Step %d: [%d, %d]\n", i + 1, path[i].x, path[i].y);
        }
        printf("Step %d: [%d, %d] - End\n", path[0].x, path[0].y);
    } else {
        printf("No path found.\n");
    }
}

int main() {
    char maze[MAX_SIZE][MAX_SIZE] = {
        {WALL, WALL, WALL, WALL, WALL, WALL, WALL},
        {WALL, START, PATH, WALL, PATH, PATH, WALL},
        {WALL, PATH, PATH, WALL, PATH, WALL, WALL},
        {WALL, WALL, PATH, PATH, PATH, PATH, WALL},
        {WALL, WALL, WALL, WALL, WALL, END, WALL},
        {WALL, WALL, WALL, WALL, WALL, WALL, WALL}
    };
    
    Position start = {1, 1}; // Starting position (1,1)
    Position end = {4, 5};   // Ending position (4,5)
    int rows = 6;
    int cols = 7;

    printf("Maze:\n");
    printMaze(maze, rows, cols);
    
    findRoute(maze, rows, cols, start, end);
    return 0;
}