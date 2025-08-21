//Falcon2-11B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_GRID_SIZE 100
#define MAX_STEPS 1000

// Define the grid as a 2D array of nodes
int grid[MAX_GRID_SIZE][MAX_GRID_SIZE];

// Define the start and end points of the grid
int startX = 0;
int startY = 0;
int endX = MAX_GRID_SIZE - 1;
int endY = MAX_GRID_SIZE - 1;

// Function to initialize the grid
void initializeGrid() {
    for (int i = 0; i < MAX_GRID_SIZE; i++) {
        for (int j = 0; j < MAX_GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

// Function to calculate the cost of moving from one node to another
int calculateCost(int x1, int y1, int x2, int y2) {
    int dx = abs(x1 - x2);
    int dy = abs(y1 - y2);
    return sqrt(dx * dx + dy * dy);
}

// Function to perform the A* pathfinding algorithm
int findPath(int startX, int startY, int endX, int endY) {
    // Initialize the start and end nodes
    grid[startX][startY] = 0;
    grid[endX][endY] = 0;

    // Create a queue for storing the nodes to be explored
    int queue[MAX_STEPS];
    int front = 0;
    int rear = 0;

    // Add the start node to the queue
    queue[rear++] = startX;
    queue[rear++] = startY;

    // Set the cost of the start node to 0
    grid[startX][startY] = 0;

    // Loop until the queue is empty
    while (rear!= front) {
        // Get the current node from the front of the queue
        int x = queue[front];
        int y = queue[front + 1];
        front++;

        // Check if the current node is the end node
        if (x == endX && y == endY) {
            return grid[x][y];
        }

        // Check if the current node has been visited before
        if (grid[x][y]!= 0) {
            continue;
        }

        // Loop through all the neighboring nodes
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                // Check if the neighboring node is within the grid bounds
                if (x + i >= 0 && x + i < MAX_GRID_SIZE &&
                    y + j >= 0 && y + j < MAX_GRID_SIZE) {
                    // Calculate the cost of moving to the neighboring node
                    int cost = calculateCost(x, y, x + i, y + j);

                    // Check if the neighboring node has a lower cost than the current node
                    if (grid[x + i][y + j] > grid[x][y] + cost) {
                        // Update the cost of the neighboring node
                        grid[x + i][y + j] = grid[x][y] + cost;

                        // Add the neighboring node to the queue
                        queue[rear++] = x + i;
                        queue[rear++] = y + j;
                    }
                }
            }
        }
    }

    // If the end node is not found, return -1
    return -1;
}

// Main function
int main() {
    // Initialize the grid
    initializeGrid();

    // Perform the A* pathfinding algorithm
    int pathCost = findPath(startX, startY, endX, endY);

    // Print the path cost
    printf("Path cost: %d\n", pathCost);

    return 0;
}