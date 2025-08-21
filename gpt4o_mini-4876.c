//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROW 10
#define COL 10

// A structure to hold a cell's coordinates
typedef struct {
    int x;
    int y;
} Cell;

// Directions for moving up, down, left, right
int rowDelta[] = { -1, 1, 0, 0 };
int colDelta[] = { 0, 0, -1, 1 };

// Function to check if a cell is valid (within boundaries and not an obstacle)
int isValid(int maze[ROW][COL], int visited[ROW][COL], int x, int y) {
    return (x >= 0 && x < ROW && y >= 0 && y < COL && maze[x][y] == 0 && !visited[x][y]);
}

// Function to print the path taken
void printPath(Cell path[], int pathLength) {
    printf("Path taken:\n");
    for (int i = 0; i < pathLength; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

// The main function for the pathfinding algorithm
int findPath(int maze[ROW][COL], Cell start, Cell end) {
    // Create a visited array to keep track of visited cells
    int visited[ROW][COL];
    memset(visited, 0, sizeof(visited));

    // Create a stack to store the path
    Cell stack[ROW * COL];
    int top = -1;

    // Push the start coordinates onto the stack
    stack[++top] = start;
    visited[start.x][start.y] = 1;

    // Array to keep track of the path taken
    Cell path[ROW * COL];
    int pathLength = 0;

    // Start searching for the path
    while (top >= 0) {
        Cell current = stack[top--];
        path[pathLength++] = current;

        // If the end cell is reached, print the path and return
        if (current.x == end.x && current.y == end.y) {
            printPath(path, pathLength);
            return 1;
        }

        // Explore the neighboring cells
        for (int i = 0; i < 4; i++) {
            int newX = current.x + rowDelta[i];
            int newY = current.y + colDelta[i];

            if (isValid(maze, visited, newX, newY)) {
                stack[++top] = (Cell){newX, newY};
                visited[newX][newY] = 1;
            }
        }
        pathLength--;  // Backtrack
    }

    printf("No path found\n");
    return 0;
}

// Function to display the maze
void displayMaze(int maze[ROW][COL]) {
    printf("Maze Layout:\n");
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Create a maze (0 = path, 1 = obstacle)
    int maze[ROW][COL] = {
        {0, 1, 0, 0, 0, 1, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 0},
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 1, 0, 1, 0, 0},
        {1, 1, 1, 1, 0, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 1, 1, 1, 1, 0, 0, 0, 0}
    };

    displayMaze(maze);

    // Define starting and ending cells
    Cell start = {0, 0}; // Top-Left corner
    Cell end = {9, 9};   // Bottom-Right corner

    // Call the pathfinding function
    findPath(maze, start, end);

    return 0;
}