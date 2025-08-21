//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define ROWS 5
#define COLS 5

// A utility function to find the manhattan distance between two coordinates
int manhattanDistance(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// A utility function to find the minimum of two numbers
int min(int a, int b) {
    return (a < b) ? a : b;
}

// A function to find the shortest path between a given source cell to a destination cell in a 2D maze.
// The maze is represented as a 2D array of 0s and 1s, where 0 represents a walkable cell and 1 represents a blocked cell.
// The source cell is represented by the coordinates (sx, sy) and the destination cell is represented by the coordinates (dx, dy).
int shortestPath(int maze[][COLS], int sx, int sy, int dx, int dy) {
    // Create a 2D array to store the distances from the source cell to each cell in the maze.
    int distance[ROWS][COLS];

    // Initialize all distances to infinity.
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            distance[i][j] = INT_MAX;
        }
    }

    // Set the distance of the source cell to 0.
    distance[sx][sy] = 0;

    // Create a queue to store the cells that need to be processed.
    int queue[ROWS * COLS][2];
    int front = 0;
    int rear = 0;

    // Enqueue the source cell.
    queue[rear][0] = sx;
    queue[rear][1] = sy;
    rear++;

    // While the queue is not empty, continue processing cells.
    while (front != rear) {
        // Dequeue the front cell from the queue.
        int x = queue[front][0];
        int y = queue[front][1];
        front++;

        // If the front cell is the destination cell, return the distance to the destination cell.
        if (x == dx && y == dy) {
            return distance[x][y];
        }

        // If the front cell is not the destination cell, continue processing it.

        // Check the cell to the right of the front cell.
        if (x + 1 < COLS && maze[x + 1][y] == 0) {
            // If the cell to the right of the front cell is walkable and its distance is greater than the distance to the front cell plus the cost of moving to the right, update the distance of the cell to the right of the front cell.
            if (distance[x + 1][y] > distance[x][y] + 1) {
                distance[x + 1][y] = distance[x][y] + 1;

                // Enqueue the cell to the right of the front cell.
                queue[rear][0] = x + 1;
                queue[rear][1] = y;
                rear++;
            }
        }

        // Check the cell below the front cell.
        if (y + 1 < ROWS && maze[x][y + 1] == 0) {
            // If the cell below the front cell is walkable and its distance is greater than the distance to the front cell plus the cost of moving below, update the distance of the cell below the front cell.
            if (distance[x][y + 1] > distance[x][y] + 1) {
                distance[x][y + 1] = distance[x][y] + 1;

                // Enqueue the cell below the front cell.
                queue[rear][0] = x;
                queue[rear][1] = y + 1;
                rear++;
            }
        }

        // Check the cell to the left of the front cell.
        if (x - 1 >= 0 && maze[x - 1][y] == 0) {
            // If the cell to the left of the front cell is walkable and its distance is greater than the distance to the front cell plus the cost of moving to the left, update the distance of the cell to the left of the front cell.
            if (distance[x - 1][y] > distance[x][y] + 1) {
                distance[x - 1][y] = distance[x][y] + 1;

                // Enqueue the cell to the left of the front cell.
                queue[rear][0] = x - 1;
                queue[rear][1] = y;
                rear++;
            }
        }

        // Check the cell above the front cell.
        if (y - 1 >= 0 && maze[x][y - 1] == 0) {
            // If the cell above the front cell is walkable and its distance is greater than the distance to the front cell plus the cost of moving above, update the distance of the cell above the front cell.
            if (distance[x][y - 1] > distance[x][y] + 1) {
                distance[x][y - 1] = distance[x][y] + 1;

                // Enqueue the cell above the front cell.
                queue[rear][0] = x;
                queue[rear][1] = y - 1;
                rear++;
            }
        }
    }

    // If the destination cell is unreachable, return -1.
    return -1;
}

int main() {
    // Create a 2D maze.
    int maze[ROWS][COLS] = {
        {0, 1, 0, 0, 0},
        {0, 1, 0, 1, 0},
        {0, 0, 0, 0, 0},
        {1, 1, 1, 0, 0},
        {0, 0, 0, 0, 0}
    };

    // Find the shortest path between the source cell and the destination cell.
    int shortestDistance = shortestPath(maze, 0, 0, 4, 4);

    // Print the shortest path.
    if (shortestDistance == -1) {
        printf("The destination cell is unreachable.\n");
    } else {
        printf("The shortest path between the source cell and the destination cell is %d.\n", shortestDistance);
    }

    return 0;
}