//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to check if a node is valid
bool isValid(int x, int y, int w, int h) {
    return (x >= 0 && x < w && y >= 0 && y < h);
}

// Function to find path from start to goal
void findPath(int startX, int startY, int goalX, int goalY, int w, int h) {
    bool visited[w][h]; // Create a boolean array to keep track of visited nodes
    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            visited[i][j] = false;
        }
    }

    // Mark the start node as visited
    visited[startX][startY] = true;

    // Create a queue for BFS
    int queue[1000];
    int front = 0, rear = -1;
    queue[++rear] = startX * w + startY; // Push start node to queue

    while (front < rear) {
        int currentX = queue[front] / w;
        int currentY = queue[front] % w;

        front++;

        // Check if the current node is the goal
        if (currentX == goalX && currentY == goalY) {
            printf("Found path from (%d, %d) to (%d, %d)\n", startX, startY, goalX, goalY);
            break;
        }

        // Check neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                int newX = currentX + dx;
                int newY = currentY + dy;

                if (isValid(newX, newY, w, h)) {
                    if (!visited[newX][newY]) {
                        visited[newX][newY] = true;
                        queue[++rear] = newX * w + newY; // Push new node to queue
                    }
                }
            }
        }
    }
}

int main() {
    int w = 10, h = 10; // Width and height of the grid
    int startX = 5, startY = 5; // Start position
    int goalX = 7, goalY = 7; // Goal position

    findPath(startX, startY, goalX, goalY, w, h);

    return 0;
}