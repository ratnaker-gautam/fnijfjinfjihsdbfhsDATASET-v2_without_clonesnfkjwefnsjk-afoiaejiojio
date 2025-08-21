//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to find the shortest path between two points using A* algorithm
int findShortestPath(int x1, int y1, int x2, int y2) {
    // Define the dimensions of the grid
    int width = 10;
    int height = 10;

    // Create the grid
    int grid[height][width];

    // Initialize the grid with obstacles
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if ((i == y1 && j == x1) || (i == y2 && j == x2)) {
                grid[i][j] = 0;
            } else {
                grid[i][j] = -1;
            }
        }
    }

    // Define the start and end points
    int startX = 3;
    int startY = 3;
    int endX = 7;
    int endY = 7;

    // Set the start and end points in the grid
    grid[startY][startX] = 0;
    grid[endY][endX] = 0;

    // Define the heuristic function
    int heuristic(int x1, int y1, int x2, int y2) {
        return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
    }

    // Define the neighbors function
    int neighbors(int x, int y) {
        int count = 0;
        if (x > 0 && grid[y][x - 1]!= -1) {
            count++;
        }
        if (x < width - 1 && grid[y][x + 1]!= -1) {
            count++;
        }
        if (y > 0 && grid[y - 1][x]!= -1) {
            count++;
        }
        if (y < height - 1 && grid[y + 1][x]!= -1) {
            count++;
        }
        return count;
    }

    // Define the cost function
    int cost(int x1, int y1, int x2, int y2) {
        return heuristic(x1, y1, x2, y2) + 1;
    }

    // Define the priority queue
    int pq[1000];
    int pq_size = 0;

    // Push the start point to the priority queue
    pq[pq_size++] = startX * width + startY;

    // Define the distance and g functions
    int distance[height][width];
    int g[height][width];

    // Initialize the distance and g functions
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            distance[i][j] = -1;
            g[i][j] = -1;
        }
    }

    // Define the while loop to find the shortest path
    int found = 0;
    while (!found) {
        // Find the point with the smallest f value
        int min_f = pq[0];
        int min_f_index = 0;
        for (int i = 1; i < pq_size; i++) {
            if (pq[i] < min_f) {
                min_f = pq[i];
                min_f_index = i;
            }
        }

        // Pop the point with the smallest f value from the priority queue
        int x = pq[min_f_index] / width;
        int y = pq[min_f_index] % width;

        // If the current point is the end point, then we have found the shortest path
        if (x == endX && y == endY) {
            found = 1;
        } else {
            // Set the current point as the parent point
            distance[y][x] = g[y][x] = pq[min_f_index];

            // Update the g value for the neighbors of the current point
            for (int i = 0; i < neighbors(x, y); i++) {
                int new_g = g[y][x] + cost(x, y, x + (i % 2), y + i / 2);
                if (distance[y + i / 2][x + i % 2] < 0 && new_g < g[y + i / 2][x + i % 2]) {
                    g[y + i / 2][x + i % 2] = new_g;
                }
            }

            // Push the points with the updated g values to the priority queue
            for (int i = 0; i < neighbors(x, y); i++) {
                pq[pq_size++] = g[y + i / 2][x + i % 2] * width + y + i / 2;
            }
        }
    }

    // Print the shortest path
    printf("Shortest path: ");
    int x = endX;
    int y = endY;
    while (x!= startX || y!= startY) {
        if (x > startX && x < width - 1 && y > startY && y < height - 1) {
            printf("(%d, %d) ", x, y);
        }
        x += (x - startX > 0)? 1 : -1;
        y += (y - startY > 0)? 1 : -1;
    }
    printf("(%d, %d)\n", x, y);

    return 0;
}

int main() {
    int x1 = 3;
    int y1 = 3;
    int x2 = 7;
    int y2 = 7;
    findShortestPath(x1, y1, x2, y2);
    return 0;
}