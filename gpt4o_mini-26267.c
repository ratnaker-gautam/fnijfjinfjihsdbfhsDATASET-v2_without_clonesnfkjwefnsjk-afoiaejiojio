//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: cheerful
#include <stdio.h>
#include <stdbool.h>

#define MAZE_SIZE 5

void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]);
bool findPath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int sol[MAZE_SIZE][MAZE_SIZE]);

int main() {
    // A cheerful maze arranged in a grid where 0 is the path and 1 is a wall
    char maze[MAZE_SIZE][MAZE_SIZE] = {
        { 0, 1, 0, 0, 0 },
        { 0, 1, 0, 1, 0 },
        { 0, 0, 0, 1, 0 },
        { 1, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0 }
    };

    int solution[MAZE_SIZE][MAZE_SIZE] = { {0} };

    printf("🌟 Welcome to the Maze Route Finder! 🌟\n");
    printf("Here is the maze we will conquer together:\n\n");
    printMaze(maze);

    // Start the adventure at the top-left corner
    if (findPath(maze, 0, 0, solution)) {
        printf("\n🎉 Hooray! We found a path through the maze! 🎉\n");
        printf("Here is the route we've taken:\n\n");
        printMaze((char (*)[MAZE_SIZE]) solution);
    } else {
        printf("\n😢 Oh no! There seems to be no route through the maze! 😢\n");
    }

    return 0;
}

void printMaze(char maze[MAZE_SIZE][MAZE_SIZE]) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (maze[i][j] == 1) {
                printf("🧱 "); // Wall
            } else {
                printf("🚪 "); // Path
            }
        }
        printf("\n");
    }
}

bool findPath(char maze[MAZE_SIZE][MAZE_SIZE], int x, int y, int sol[MAZE_SIZE][MAZE_SIZE]) {
    // Check if we reached the end of the maze
    if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
        sol[x][y] = 1; // Mark the path in solution
        return true;
    }

    // Check if the position is valid
    if (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] == 0) {
        // Mark the current cell as part of the solution path
        sol[x][y] = 1;

        // Move forward in the x direction
        if (findPath(maze, x + 1, y, sol)) {
            return true;
        }
        // Move down in the y direction
        if (findPath(maze, x, y + 1, sol)) {
            return true;
        }
        // Move left in the x direction
        if (findPath(maze, x - 1, y, sol)) {
            return true;
        }
        // Move up in the y direction
        if (findPath(maze, x, y - 1, sol)) {
            return true;
        }
        
        // If none of the above movements worked, backtrack
        sol[x][y] = 0;
    }
    return false;
}