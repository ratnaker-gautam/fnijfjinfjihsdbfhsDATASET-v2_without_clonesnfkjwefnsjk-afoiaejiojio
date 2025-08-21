//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    // Declare maze variables
    int maze_width = 10;
    int maze_height = 10;
    int start_x = 0;
    int start_y = 0;
    int goal_x = 9;
    int goal_y = 9;

    // Create maze using array
    int maze[maze_height][maze_width];
    for (int i = 0; i < maze_height; i++) {
        for (int j = 0; j < maze_width; j++) {
            maze[i][j] = 0;
        }
    }

    // Generate maze
    for (int i = 0; i < maze_height; i++) {
        for (int j = 0; j < maze_width; j++) {
            int r = rand() % 2;
            if (r == 0) {
                maze[i][j] = 1;
            }
        }
    }

    // Set start and goal coordinates
    maze[start_y][start_x] = 2;
    maze[goal_y][goal_x] = 2;

    // Define maze_route function
    void maze_route(int start_x, int start_y, int goal_x, int goal_y, int maze_width, int maze_height) {
        // Declare variables
        int current_x = start_x;
        int current_y = start_y;
        int directions[4] = {0, 0, 0, 0};
        int steps = 0;

        // Define directions
        int up = 1;
        int down = 2;
        int left = 3;
        int right = 4;

        // Define movements
        int move_up = maze[current_y - 1][current_x];
        int move_down = maze[current_y + 1][current_x];
        int move_left = maze[current_y][current_x - 1];
        int move_right = maze[current_y][current_x + 1];

        // Find route
        while (maze[goal_y][goal_x]!= 2) {
            if (move_up == 1 && move_down == 1 && move_left == 1 && move_right == 1) {
                // No valid moves, reset
                current_x = start_x;
                current_y = start_y;
            } else if (move_up == 1 && move_down == 1 && move_left == 1) {
                // Only right direction available, move there
                current_x += 1;
                maze_route(current_x, current_y, goal_x, goal_y, maze_width, maze_height);
            } else if (move_up == 1 && move_down == 1 && move_right == 1) {
                // Only left direction available, move there
                current_x -= 1;
                maze_route(current_x, current_y, goal_x, goal_y, maze_width, maze_height);
            } else if (move_up == 1 && move_left == 1 && move_right == 1) {
                // Only down direction available, move there
                current_y += 1;
                maze_route(current_x, current_y, goal_x, goal_y, maze_width, maze_height);
            } else if (move_up == 1 && move_left == 1 && move_down == 1) {
                // Only up direction available, move there
                current_y -= 1;
                maze_route(current_x, current_y, goal_x, goal_y, maze_width, maze_height);
            } else if (move_left == 1 && move_right == 1 && move_up == 1) {
                // Only down direction available, move there
                current_x += 1;
                maze_route(current_x, current_y, goal_x, goal_y, maze_width, maze_height);
            } else if (move_left == 1 && move_right == 1 && move_down == 1) {
                // Only up direction available, move there
                current_y -= 1;
                maze_route(current_x, current_y, goal_x, goal_y, maze_width, maze_height);
            } else if (move_down == 1 && move_up == 1 && move_left == 1) {
                // Only right direction available, move there
                current_x += 1;
                maze_route(current_x, current_y, goal_x, goal_y, maze_width, maze_height);
            } else if (move_down == 1 && move_up == 1 && move_right == 1) {
                // Only left direction available, move there
                current_x -= 1;
                maze_route(current_x, current_y, goal_x, goal_y, maze_width, maze_height);
            } else if (move_down == 1 && move_left == 1 && move_right == 1) {
                // Only up direction available, move there
                current_y += 1;
                maze_route(current_x, current_y, goal_x, goal_y, maze_width, maze_height);
            } else if (move_down == 1 && move_left == 1 && move_down == 1) {
                // Only left direction available, move there
                current_x -= 1;
                maze_route(current_x, current_y, goal_x, goal_y, maze_width, maze_height);
            } else {
                // Reset and try again
                current_x = start_x;
                current_y = start_y;
            }
        }

        // Print steps
        printf("Steps: %d\n", steps);

        // Print maze route
        printf("Maze Route:\n");
        for (int i = start_y; i < goal_y + 1; i++) {
            for (int j = start_x; j < goal_x + 1; j++) {
                printf("%d ", maze[i][j]);
            }
            printf("\n");
        }
    }

    // Call maze_route function
    maze_route(start_x, start_y, goal_x, goal_y, maze_width, maze_height);

    return 0;
}