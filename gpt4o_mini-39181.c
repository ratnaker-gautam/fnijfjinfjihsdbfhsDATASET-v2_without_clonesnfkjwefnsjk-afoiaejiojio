//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Defines for the maze
#define PATH 0
#define WALL 1
#define START 2
#define END 3

int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 2, 0, 0, 1, 0, 0, 1, 0, 1},
    {1, 1, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 0, 0, 1, 1, 1, 0, 1, 1},
    {1, 1, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 0, 0, 0, 0, 1, 0, 1},
    {1, 0, 1, 1, 1, 1, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1, 3, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Structure to define a cell location
typedef struct {
    int x;
    int y;
} Position;

// Direction vectors for moving up, down, left, right
Position directions[4] = {
    {-1, 0}, // Up
    {1, 0},  // Down
    {0, -1}, // Left
    {0, 1}   // Right
};

int found = 0; // Flag to indicate if a path was found

void printMaze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (maze[i][j] == WALL)
                printf("■ ");
            else if (maze[i][j] == PATH)
                printf("  ");
            else if (maze[i][j] == START)
                printf("S ");
            else if (maze[i][j] == END)
                printf("E ");
        }
        printf("\n");
    }
}

void mazeSolver(int x, int y) {
    // Check if x, y is outside the maze boundaries or is a wall or already visited
    if (x < 0 || x >= MAZE_HEIGHT || y < 0 || y >= MAZE_WIDTH || 
        maze[x][y] == WALL || maze[x][y] == START) {
        return;
    }

    // If we reach the end
    if (maze[x][y] == END) {
        found = 1; // Found the path
        return;
    }

    // Mark as visited
    maze[x][y] = START;

    // Explore in all four directions
    for (int i = 0; i < 4; i++) {
        mazeSolver(x + directions[i].x, y + directions[i].y);
        if (found) { // Stop searching if the path is found
            return;
        }
    }

    // Backtrack: mark as unvisited
    maze[x][y] = PATH;
}

int main() {
    printf("Maze: \n");
    printMaze();

    int startX = 1, startY = 1;
    mazeSolver(startX, startY);

    if (found) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    // Optionally print the maze with the path marked
    printf("Maze after solving: \n");
    printMaze();

    return 0;
}