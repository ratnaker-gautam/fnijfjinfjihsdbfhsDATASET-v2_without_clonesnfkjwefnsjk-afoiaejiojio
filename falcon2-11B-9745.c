//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the Manhattan distance between two points
int manhattanDistance(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Function to calculate the Euclidean distance between two points
double euclideanDistance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to perform Breadth-First Search (BFS) for a given start and goal coordinates
void bfs(int startX, int startY, int goalX, int goalY) {
    int visited[100][100] = {0};
    int queue[100];
    int front = 0;
    int rear = 0;

    // Mark the start position as visited and enqueue it
    visited[startX][startY] = 1;
    queue[rear++] = startX;
    queue[rear++] = startY;

    while (front < rear) {
        // Dequeue a node from the front of the queue
        int x = queue[front++];
        int y = queue[front++];

        // Check if the current position is the goal
        if (x == goalX && y == goalY) {
            printf("Found a path from (%d, %d) to (%d, %d) using BFS.\n", startX, startY, goalX, goalY);
            return;
        }

        // Enqueue the neighboring positions
        int neighbors[4][2] = {{x - 1, y}, {x, y - 1}, {x + 1, y}, {x, y + 1}};
        for (int i = 0; i < 4; i++) {
            int neighborX = neighbors[i][0];
            int neighborY = neighbors[i][1];

            // Check if the neighboring position is within the grid and not visited
            if (neighborX >= 0 && neighborX < 100 && neighborY >= 0 && neighborY < 100 &&!visited[neighborX][neighborY]) {
                visited[neighborX][neighborY] = 1;
                queue[rear++] = neighborX;
                queue[rear++] = neighborY;
            }
        }
    }

    // If no path is found, print an error message
    printf("No path found from (%d, %d) to (%d, %d) using BFS.\n", startX, startY, goalX, goalY);
}

int main() {
    int startX = 0;
    int startY = 0;
    int goalX = 99;
    int goalY = 99;

    printf("Enter the start coordinates (x, y): ");
    scanf("%d %d", &startX, &startY);
    printf("Enter the goal coordinates (x, y): ");
    scanf("%d %d", &goalX, &goalY);

    bfs(startX, startY, goalX, goalY);

    return 0;
}