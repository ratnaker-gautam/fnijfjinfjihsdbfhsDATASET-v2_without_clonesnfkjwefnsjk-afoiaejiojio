//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define a structure to hold a node in the grid
typedef struct Node {
    int x;
    int y;
} Node;

// Function to check if a path is available between two nodes
bool checkPath(Node start, Node end, Node grid[], int gridSize) {
    // Check if the start and end nodes are the same
    if (start.x == end.x && start.y == end.y) {
        return true;
    }
    
    // Check if the start node is not the same as the end node
    if (start.x!= end.x || start.y!= end.y) {
        // Loop through all the nodes in the grid
        for (int i = 0; i < gridSize; i++) {
            if (grid[i].x == end.x && grid[i].y == end.y) {
                return true;
            }
        }
    }
    
    // If no path is found, return false
    return false;
}

// Function to generate a random grid of nodes
void generateGrid(Node grid[], int gridSize) {
    // Loop through the grid and generate random nodes
    for (int i = 0; i < gridSize; i++) {
        grid[i].x = rand() % 10 + 1;
        grid[i].y = rand() % 10 + 1;
    }
}

// Function to print the grid
void printGrid(Node grid[], int gridSize) {
    // Loop through the grid and print the nodes
    for (int i = 0; i < gridSize; i++) {
        printf("(%d,%d) ", grid[i].x, grid[i].y);
    }
    printf("\n");
}

// Main function
int main() {
    int gridSize = 10;
    Node grid[gridSize];
    generateGrid(grid, gridSize);
    printGrid(grid, gridSize);
    
    // Find a path between two random nodes
    int startX = rand() % gridSize;
    int startY = rand() % gridSize;
    int endX = rand() % gridSize;
    int endY = rand() % gridSize;
    
    Node start = {startX, startY};
    Node end = {endX, endY};
    
    bool foundPath = checkPath(start, end, grid, gridSize);
    
    if (foundPath) {
        printf("A path exists between (%d,%d) and (%d,%d)\n", start.x, start.y, end.x, end.y);
    } else {
        printf("No path exists between (%d,%d) and (%d,%d)\n", start.x, start.y, end.x, end.y);
    }
    
    return 0;
}