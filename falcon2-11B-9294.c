//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

#define MAX_COORD 100
#define DIRECTION_SIZE 8

// Define directions
const char* directions[] = { "North", "East", "South", "West", "North-East", "North-West", "South-East", "South-West" };

// Calculate distance between two coordinates
int distance(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    return (dx + dy);
}

// Find the closest path
void findPath(int startX, int startY, int endX, int endY, int grid[MAX_COORD][MAX_COORD]) {
    // Initialize the visited and parent arrays
    int visited[MAX_COORD][MAX_COORD] = {0};
    int parent[MAX_COORD][MAX_COORD] = {0};

    // Check if start and end coordinates are the same
    if (startX == endX && startY == endY) {
        printf("You are already at your destination.\n");
        return;
    }

    // Mark the start and end coordinates as visited
    visited[startX][startY] = 1;
    visited[endX][endY] = 1;

    // Create a queue for the A* algorithm
    int queue[DIRECTION_SIZE][MAX_COORD][MAX_COORD];
    int front = 0;
    int rear = 0;

    // Enqueue the start coordinate
    queue[0][startX][startY] = 0;
    rear++;

    // Loop until the queue is empty
    while (front < rear) {
        // Get the first element from the queue
        int currentX = queue[0][startX][startY];
        int currentY = startY;
        int direction = 0;

        // Pop the element from the queue
        front++;

        // Loop through all possible directions
        for (int i = 0; i < DIRECTION_SIZE; i++) {
            // Calculate the new coordinates
            int newX = currentX + directions[i][0];
            int newY = currentY + directions[i][1];

            // Check if the new coordinates are within the grid bounds
            if (newX >= 0 && newX < MAX_COORD && newY >= 0 && newY < MAX_COORD) {
                // Check if the new coordinates are unvisited and have not been marked as visited by a better path
                if (!visited[newX][newY] && distance(newX, newY, endX, endY) < distance(currentX, currentY, endX, endY)) {
                    // Mark the new coordinates as visited
                    visited[newX][newY] = 1;

                    // Calculate the cost of the new path
                    int newCost = distance(newX, newY, currentX, currentY) + distance(newX, newY, endX, endY);

                    // Check if the new path is shorter than the current path
                    if (parent[currentX][currentY] == 0 || newCost < distance(currentX, currentY, parent[currentX][currentY], currentY)) {
                        // Update the parent and cost arrays
                        parent[newX][newY] = currentX;
                        parent[currentX][currentY] = newX;
                        queue[direction][newX][newY] = newCost;

                        // Enqueue the new coordinates
                        queue[direction % DIRECTION_SIZE][newX][newY] = rear;
                        rear++;
                    }
                }
            }
        }
    }

    // Print the path
    printf("Path found:\n");
    int currentX = endX;
    int currentY = endY;
    printf("%s", directions[parent[currentX][currentY] % DIRECTION_SIZE]);
    while (currentX!= startX || currentY!= startY) {
        printf(" %s", directions[parent[currentX][currentY] % DIRECTION_SIZE]);
        currentX = parent[currentX][currentY];
        currentY = parent[currentX][currentY] + directions[parent[currentX][currentY] % DIRECTION_SIZE][1];
    }
    printf("\n");
}

int main() {
    // Create the grid
    int grid[MAX_COORD][MAX_COORD] = {0};
    for (int i = 0; i < MAX_COORD; i++) {
        for (int j = 0; j < MAX_COORD; j++) {
            grid[i][j] = -1;
        }
    }

    // Define the start and end coordinates
    int startX = 10;
    int startY = 20;
    int endX = 30;
    int endY = 40;

    // Call the findPath function
    findPath(startX, startY, endX, endY, grid);

    return 0;
}