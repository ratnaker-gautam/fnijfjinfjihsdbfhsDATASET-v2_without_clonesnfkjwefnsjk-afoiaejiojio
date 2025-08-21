//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the maximum size of the maze
#define MAZE_SIZE 21

// Define the coordinates of the maze
int maze[MAZE_SIZE][MAZE_SIZE] = {0};

// Define the start and end points of the maze
int start_x, start_y;
int end_x, end_y;

// Define the pathfinding algorithm
void pathfinding(int x, int y) {
    // Initialize the algorithm
    int path[MAZE_SIZE][MAZE_SIZE] = {0};
    path[start_y][start_x] = 1;
    int path_size = 1;

    // Explore the maze
    while (path_size > 0) {
        // Find the next cell to explore
        int min_distance = MAZE_SIZE;
        int next_x, next_y;
        for (int i = 0; i < MAZE_SIZE; i++) {
            for (int j = 0; j < MAZE_SIZE; j++) {
                if (path[i][j] == 1 && maze[i][j] == 0 && (i - start_y) * (i - start_y) + (j - start_x) * (j - start_x) < min_distance) {
                    min_distance = (i - start_y) * (i - start_y) + (j - start_x) * (j - start_x);
                    next_x = i;
                    next_y = j;
                }
            }
        }

        // Update the path
        path[next_y][next_x] = 1;
        path_size++;

        // Check if the end point is reached
        if (next_x == end_x && next_y == end_y) {
            printf("Path found!\n");
            return;
        }
    }

    printf("No path found.\n");
}

// Define the main function
int main() {
    // Initialize the maze
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    // Define the start and end points of the maze
    start_x = rand() % MAZE_SIZE;
    start_y = rand() % MAZE_SIZE;
    end_x = rand() % MAZE_SIZE;
    end_y = rand() % MAZE_SIZE;

    // Run the pathfinding algorithm
    pathfinding(start_x, start_y);

    return 0;
}