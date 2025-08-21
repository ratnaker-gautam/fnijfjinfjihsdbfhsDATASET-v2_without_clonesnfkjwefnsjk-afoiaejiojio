//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 5

// Define the maze structure
typedef struct {
    int x;
    int y;
} Position;

// The maze to navigate
char maze[MAZE_SIZE][MAZE_SIZE] = {
    {'S', '1', '1', '1', '0'},
    {'0', '0', '1', '0', '1'},
    {'1', '0', '1', '0', '1'},
    {'1', '0', '0', '0', '0'},
    {'1', '1', '1', '1', 'E'}
};

// Directions for moving in the maze (right, down, left, up)
int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };

// Function to print the maze
void printMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a position is valid
int isValid(int x, int y) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && (maze[x][y] == '0' || maze[x][y] == 'E'));
}

// Function to perform DFS to find the path
int findPath(int x, int y) {
    // Check if we have reached the end
    if (maze[x][y] == 'E') {
        return 1;
    }

    // Mark the cell as visited
    maze[x][y] = 'x';

    // Explore all four possible directions
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (isValid(newX, newY)) {
            if (findPath(newX, newY)) {
                return 1; // Path found
            }
        }
    }

    // Backtrack and unmark the cell
    maze[x][y] = '0';
    return 0; // Path not found
}

int main() {
    // Start position of the maze (marked as 'S')
    Position start;
    start.x = 0;
    start.y = 0;

    printf("Initial Maze:\n");
    printMaze();

    if (findPath(start.x, start.y)) {
        printf("\nPath found:\n");
    } else {
        printf("\nNo path exists.\n");
    }

    // Print the maze with the path
    printMaze();

    return 0;
}