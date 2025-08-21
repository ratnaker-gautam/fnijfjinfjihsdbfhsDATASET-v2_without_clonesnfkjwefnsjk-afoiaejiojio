//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 10

void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]);
bool findRoute(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int exitX, int exitY, bool visited[MAZE_SIZE][MAZE_SIZE]);

int main() {
    char maze[MAZE_SIZE][MAZE_SIZE] = {
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
        {'#', ' ', ' ', '#', ' ', ' ', ' ', '#', 'E', '#'},
        {'#', ' ', '#', '#', ' ', '#', ' ', ' ', ' ', '#'},
        {'#', ' ', '#', ' ', ' ', '#', '#', '#', ' ', '#'},
        {'#', ' ', '#', ' ', '#', '#', ' ', ' ', ' ', '#'},
        {'#', ' ', ' ', ' ', '#', '#', '#', '#', ' ', '#'},
        {'#', ' ', '#', '#', '#', ' ', ' ', '#', ' ', '#'},
        {'#', ' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', ' ', '#'},
        {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
    };

    int startX = 1, startY = 1;  // Starting coordinates (1,1)
    int exitX = 1, exitY = 8;    // Exit coordinates (1,8)
    
    printf("Maze:\n");
    printMaze(maze);

    bool visited[MAZE_SIZE][MAZE_SIZE] = { false };

    if (findRoute(maze, startX, startY, exitX, exitY, visited)) {
        printf("A route has been found! \n");
    } else {
        printf("No route exists to the exit!\n");
    }

    return 0;
}

void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool findRoute(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int exitX, int exitY, bool visited[MAZE_SIZE][MAZE_SIZE]) {
    if (x < 0 || x >= MAZE_SIZE || y < 0 || y >= MAZE_SIZE) return false;       // Out of bounds
    if (maze[x][y] == '#' || visited[x][y]) return false;                       // Wall or already visited
    if (x == exitX && y == exitY) {                                             // Found exit
        printf("Found exit at (%d, %d)\n", x, y);
        return true;
    }

    visited[x][y] = true; // Mark current cell as visited

    // Attempt to move in all possible directions: up, down, left, right
    if (findRoute(maze, x - 1, y, exitX, exitY, visited) ||  // up
        findRoute(maze, x + 1, y, exitX, exitY, visited) ||  // down
        findRoute(maze, x, y - 1, exitX, exitY, visited) ||  // left
        findRoute(maze, x, y + 1, exitX, exitY, visited)) {  // right
        return true; // one of the paths led to the exit
    }

    visited[x][y] = false; // Backtrack
    return false; // No route found
}