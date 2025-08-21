//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to find the shortest path between two points on a grid
void shortestPath(int grid[][20], int startX, int startY, int endX, int endY) {
    // Variables to keep track of the current position and the shortest distance
    int x = startX;
    int y = startY;
    int dist = 100;

    // Create a boolean array to mark the visited cells
    int visited[20][20] = {0};

    // Loop until the goal is reached or the maximum distance is reached
    while (dist < 100 && x!= endX && y!= endY) {
        // Check the neighboring cells
        int x1 = x - 1;
        int y1 = y - 1;
        int x2 = x + 1;
        int y2 = y + 1;

        if (x1 >= 0 && x1 < 20 && y1 >= 0 && y1 < 20 && grid[x1][y1] == 0 && visited[x1][y1] == 0) {
            visited[x1][y1] = 1;
            dist = grid[x1][y1] + dist;
            x = x1;
            y = y1;
        }

        if (x2 >= 0 && x2 < 20 && y2 >= 0 && y2 < 20 && grid[x2][y2] == 0 && visited[x2][y2] == 0) {
            visited[x2][y2] = 1;
            dist = grid[x2][y2] + dist;
            x = x2;
            y = y2;
        }
    }

    // Print the shortest path
    printf("Shortest path: (%d, %d) -> (%d, %d)\n", startX, startY, endX, endY);
}

int main() {
    // Create a grid with obstacles
    int grid[20][20] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Set the start and end points
    int startX = 3;
    int startY = 3;
    int endX = 9;
    int endY = 9;

    // Call the shortestPath function
    shortestPath(grid, startX, startY, endX, endY);

    return 0;
}