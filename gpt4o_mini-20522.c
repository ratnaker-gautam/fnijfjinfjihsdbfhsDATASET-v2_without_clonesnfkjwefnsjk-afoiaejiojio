//GPT-4o-mini DATASET v1.0 Category: Pathfinding algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define N 5  // Size of the grid

// Directions for moving in the grid
int row[] = {-1, 1, 0, 0}; // Up, down
int col[] = {0, 0, -1, 1}; // Left, right

// Structure to hold a point in the grid
typedef struct {
    int x, y;
} Point;

// Structure for each cell in the grid
typedef struct Cell {
    bool isObstacle;   // Is this cell an obstacle?
    int dist;         // Distance from the start point
    bool visited;     // If this cell has been visited
} Cell;

// Function to check if a grid cell is valid
bool isValid(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < N);
}

// A function to implement the Breadth-First Search pathfinding algorithm
void bfs(Cell grid[N][N], Point start, Point target) {
    // Initialize the queue
    Point queue[N * N];
    int front = -1, rear = -1;
    
    // Start from the starting point
    queue[++rear] = start;
    grid[start.x][start.y].visited = true;
    grid[start.x][start.y].dist = 0;

    // Perform BFS
    while (front < rear) {
        Point curr = queue[++front];

        // If we reach the target
        if (curr.x == target.x && curr.y == target.y) {
            printf("Path found with length: %d\n", grid[curr.x][curr.y].dist);
            return;
        }

        // Explore the neighbors
        for (int i = 0; i < 4; i++) {
            int newX = curr.x + row[i];
            int newY = curr.y + col[i];

            if (isValid(newX, newY) && !grid[newX][newY].isObstacle && !grid[newX][newY].visited) {
                grid[newX][newY].visited = true;
                grid[newX][newY].dist = grid[curr.x][curr.y].dist + 1; // Distance from starting point
                queue[++rear] = (Point){newX, newY};
            }
        }
    }

    printf("No path found\n");
}

// Function to create and initialize grid cells
void initializeGrid(Cell grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j].isObstacle = false; // Initially, no obstacles
            grid[i][j].dist = INT_MAX;      // Infinite distance
            grid[i][j].visited = false;     // Not visited
        }
    }

    // Define some obstacles for testing
    grid[1][1].isObstacle = true;
    grid[1][2].isObstacle = true;
    grid[2][1].isObstacle = true;
}

// Function to print the grid
void printGrid(Cell grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j].isObstacle) {
                printf(" X ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    Cell grid[N][N];
    initializeGrid(grid);

    printf("Grid Map:\n");
    printGrid(grid);

    Point start = {0, 0}; // Starting point
    Point target = {4, 4}; // Target point

    printf("\nPerforming BFS from (%d, %d) to (%d, %d) ...\n", start.x, start.y, target.x, target.y);
    bfs(grid, start, target);

    return 0;
}