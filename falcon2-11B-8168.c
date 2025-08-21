//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to find the shortest path between two nodes in a grid
int findShortestPath(int grid[20][20], int startX, int startY, int endX, int endY) {
    // Initialize the distance array
    int distance[20][20];

    // Initialize the distance from the start node to itself as 0
    distance[startX][startY] = 0;

    // Create a boolean array to keep track of visited nodes
    bool visited[20][20];

    // Initialize the visited array as false
    memset(visited, false, sizeof(visited));

    // Create a queue to store the nodes to be visited
    int queue[20];
    int front = 0;
    int rear = 0;

    // Enqueue the start node
    queue[rear++] = startX * 20 + startY;

    // Repeat until the queue is empty
    while (front < rear) {
        // Dequeue a node from the queue
        int currentX = queue[front++];

        // Check if the dequeued node is the end node
        if (currentX == endX * 20 + endY) {
            return distance[currentX / 20][currentX % 20];
        }

        // Check the adjacent nodes of the current node
        int adjacentX = currentX + 1;
        int adjacentY = currentX / 20 * 20 + currentX % 20 + 1;
        int adjacentX2 = currentX + 20;
        int adjacentY2 = currentX / 20 * 20 + currentX % 20 - 1;

        // Check if the adjacent nodes are within the grid boundaries and have not been visited
        if (adjacentX >= 0 && adjacentX < 20 && adjacentY >= 0 && adjacentY < 20 &&!visited[adjacentX][adjacentY]) {
            // Update the distance of the adjacent node
            distance[adjacentX][adjacentY] = distance[currentX / 20][currentX % 20] + 1;

            // Enqueue the adjacent node
            queue[rear++] = adjacentX * 20 + adjacentY;

            // Mark the adjacent node as visited
            visited[adjacentX][adjacentY] = true;
        }

        adjacentX = currentX - 1;
        adjacentY = currentX / 20 * 20 + currentX % 20 - 1;
        adjacentX2 = currentX - 20;
        adjacentY2 = currentX / 20 * 20 + currentX % 20 + 1;

        // Check if the adjacent nodes are within the grid boundaries and have not been visited
        if (adjacentX >= 0 && adjacentX < 20 && adjacentY >= 0 && adjacentY < 20 &&!visited[adjacentX][adjacentY]) {
            // Update the distance of the adjacent node
            distance[adjacentX][adjacentY] = distance[currentX / 20][currentX % 20] + 1;

            // Enqueue the adjacent node
            queue[rear++] = adjacentX * 20 + adjacentY;

            // Mark the adjacent node as visited
            visited[adjacentX][adjacentY] = true;
        }

        adjacentX = currentX + 20;
        adjacentY = currentX / 20 * 20 + currentX % 20 - 1;
        adjacentX2 = currentX + 1;
        adjacentY2 = currentX / 20 * 20 + currentX % 20 + 1;

        // Check if the adjacent nodes are within the grid boundaries and have not been visited
        if (adjacentX >= 0 && adjacentX < 20 && adjacentY >= 0 && adjacentY < 20 &&!visited[adjacentX][adjacentY]) {
            // Update the distance of the adjacent node
            distance[adjacentX][adjacentY] = distance[currentX / 20][currentX % 20] + 1;

            // Enqueue the adjacent node
            queue[rear++] = adjacentX * 20 + adjacentY;

            // Mark the adjacent node as visited
            visited[adjacentX][adjacentY] = true;
        }
    }

    // The shortest path cannot be found
    return -1;
}

int main() {
    // Create a 2D array to represent the grid
    int grid[20][20];

    // Initialize the grid with some random values
    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            grid[i][j] = rand() % 10;
        }
    }

    // Find the shortest path between two nodes in the grid
    int startX = 0;
    int startY = 0;
    int endX = 19;
    int endY = 19;
    int shortestPath = findShortestPath(grid, startX, startY, endX, endY);

    // Print the shortest path
    if (shortestPath!= -1) {
        printf("Shortest path from (%d, %d) to (%d, %d): %d steps\n", startX, startY, endX, endY, shortestPath);
    } else {
        printf("No path found from (%d, %d) to (%d, %d)\n", startX, startY, endX, endY);
    }

    return 0;
}