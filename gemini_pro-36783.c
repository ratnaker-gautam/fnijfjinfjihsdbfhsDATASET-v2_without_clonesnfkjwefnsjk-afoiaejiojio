//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Map dimensions
#define MAP_WIDTH 100
#define MAP_HEIGHT 100

// Map data
int map[MAP_WIDTH][MAP_HEIGHT];

// Start and goal positions
int start_x;
int start_y;
int goal_x;
int goal_y;

// Pathfinding algorithm
int pathfind(int x, int y) {
    // Check if we have reached the goal
    if (x == goal_x && y == goal_y) {
        return 1; // Success
    }

    // Check if we are out of bounds
    if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT) {
        return 0; // Failure
    }

    // Check if the current cell is blocked
    if (map[x][y] == 1) {
        return 0; // Failure
    }

    // Mark the current cell as visited
    map[x][y] = 2;

    // Recursively try all possible moves
    int success = pathfind(x + 1, y) || pathfind(x - 1, y) || pathfind(x, y + 1) || pathfind(x, y - 1);

    // Unmark the current cell as visited
    map[x][y] = 0;

    // Return whether we found a path
    return success;
}

// Print the map
void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (map[x][y] == 0) {
                printf(" "); // Empty cell
            } else if (map[x][y] == 1) {
                printf("#"); // Blocked cell
            } else if (map[x][y] == 2) {
                printf("."); // Visited cell
            } else if (map[x][y] == 3) {
                printf("S"); // Start cell
            } else if (map[x][y] == 4) {
                printf("G"); // Goal cell
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the map
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[x][y] = 0;
        }
    }

    // Set the start and goal positions
    start_x = 0;
    start_y = 0;
    goal_x = MAP_WIDTH - 1;
    goal_y = MAP_HEIGHT - 1;

    // Set some obstacles
    map[10][10] = 1;
    map[20][20] = 1;
    map[30][30] = 1;

    // Mark the start and goal cells
    map[start_x][start_y] = 3;
    map[goal_x][goal_y] = 4;

    // Print the initial map
    print_map();

    // Find a path
    int success = pathfind(start_x, start_y);

    // Print the final map
    print_map();

    // Print the result
    if (success) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}