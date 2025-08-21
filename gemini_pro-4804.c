//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the map
#define MAP_WIDTH  10
#define MAP_HEIGHT 10

char map[MAP_WIDTH][MAP_HEIGHT] = {
    { '1', '1', '1', '1', '1', '1', '1', '1', '1', '1' },
    { '1', '0', '0', '0', '0', '0', '0', '0', '0', '1' },
    { '1', '0', '1', '1', '0', '1', '1', '1', '0', '1' },
    { '1', '0', '1', '0', '0', '0', '0', '0', '0', '1' },
    { '1', '0', '1', '0', '1', '1', '1', '1', '0', '1' },
    { '1', '0', '1', '0', '0', '0', '0', '0', '0', '1' },
    { '1', '0', '1', '1', '1', '1', '1', '1', '1', '1' },
    { '1', '0', '0', '0', '0', '0', '0', '0', '0', '1' },
    { '1', '0', '1', '1', '0', '1', '1', '1', '0', '1' },
    { '1', '1', '1', '1', '1', '1', '1', '1', '1', '1' },
};

// Define the start and goal positions
int start_x = 1;
int start_y = 1;
int goal_x = 8;
int goal_y = 8;

// Define the heuristic function
float heuristic(int x1, int y1, int x2, int y2) {
    return (float)sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

// Define the A* algorithm
int a_star(int start_x, int start_y, int goal_x, int goal_y) {
    // Create the open and closed sets
    int open_set[MAP_WIDTH * MAP_HEIGHT];
    int closed_set[MAP_WIDTH * MAP_HEIGHT];

    // Add the start position to the open set
    open_set[0] = start_x + start_y * MAP_WIDTH;

    // While the open set is not empty
    while (open_set[0] != -1) {
        // Get the current position from the open set
        int current_x = open_set[0] % MAP_WIDTH;
        int current_y = open_set[0] / MAP_WIDTH;

        // Remove the current position from the open set
        open_set[0] = -1;

        // Add the current position to the closed set
        closed_set[current_x + current_y * MAP_WIDTH] = 1;

        // If the current position is the goal position, return the number of steps taken
        if (current_x == goal_x && current_y == goal_y) {
            return 0;
        }

        // Check the adjacent positions
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                // If the adjacent position is not blocked and is not in the closed set
                if (map[current_x + i][current_y + j] != '1' && closed_set[(current_x + i) + (current_y + j) * MAP_WIDTH] == 0) {
                    // Add the adjacent position to the open set
                    open_set[0] = (current_x + i) + (current_y + j) * MAP_WIDTH;
                }
            }
        }
    }

    // If the goal position was not found, return -1
    return -1;
}

// Print the map
void print_map(int path[MAP_WIDTH * MAP_HEIGHT]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (path[j + i * MAP_WIDTH] == 1) {
                printf("* ");
            } else if (map[j][i] == '1') {
                printf("# ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Find the path using A*
    int path[MAP_WIDTH * MAP_HEIGHT];
    int steps = a_star(start_x, start_y, goal_x, goal_y);

    // Print the path
    print_map(path);

    return 0;
}