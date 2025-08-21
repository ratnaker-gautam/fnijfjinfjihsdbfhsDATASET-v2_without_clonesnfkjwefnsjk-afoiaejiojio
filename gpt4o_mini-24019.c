//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 5

void initializeMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = '.';
        }
    }

    // Creating a simple maze 
    maze[1][1] = '#'; // wall
    maze[1][2] = '#'; // wall
    maze[2][1] = '#'; // wall
    maze[3][2] = '#'; // wall
    maze[4][1] = '#'; // wall
    
    maze[0][0] = 'S'; // start
    maze[4][4] = 'E'; // end
}

void printMaze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int searchMaze(char maze[ROWS][COLS], int x, int y, int targetX, int targetY, int visited[ROWS][COLS]) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) // out of bounds
        return 0;

    if (maze[x][y] == '#') // wall
        return 0;

    if (visited[x][y]) // already visited
        return 0;

    visited[x][y] = 1; // mark as visited

    // If it's the target (Ending point)
    if (x == targetX && y == targetY) {
        maze[x][y] = 'X'; // mark the path
        printMaze(maze);
        return 1;
    }

    // Mark the current position in the path
    maze[x][y] = 'X';
    printMaze(maze);
    printf("\nExploring: (%d, %d)\n", x, y);

    // Explore in all four directions
    if (searchMaze(maze, x + 1, y, targetX, targetY, visited) || // down
        searchMaze(maze, x - 1, y, targetX, targetY, visited) || // up
        searchMaze(maze, x, y + 1, targetX, targetY, visited) || // right
        searchMaze(maze, x, y - 1, targetX, targetY, visited)) { // left
        return 1;
    }

    // Retract the move if not found
    maze[x][y] = '.'; // backtrack
    return 0;
}

int main() {
    char maze[ROWS][COLS];
    initializeMaze(maze);
    
    printf("Initial Maze:\n");
    printMaze(maze);
    
    int visited[ROWS][COLS] = {0};
    int targetX = 4, targetY = 4; // Searching for the exit point

    if (searchMaze(maze, 0, 0, targetX, targetY, visited)) {
        printf("Path to exit found!\n");
    } else {
        printf("No path to exit found!\n");
    }

    return 0;
}