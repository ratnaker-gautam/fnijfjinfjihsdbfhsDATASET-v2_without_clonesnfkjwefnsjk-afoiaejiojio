//Falcon2-11B DATASET v1.0 Category: Pathfinding algorithms ; Style: Ada Lovelace
#include <stdio.h>
#include <stdbool.h>

// Function to check if a point is within the grid bounds
bool is_valid(int x, int y) {
    return (x >= 0 && x < 10 && y >= 0 && y < 10);
}

// Function to find a path from start to goal
bool find_path(int start[2], int goal[2], int grid[10][10], int grid_size) {
    // Set start and goal as visited
    int start_visited = 0;
    int goal_visited = 0;

    // Queue for BFS
    int queue[100];
    int queue_size = 0;

    // Mark start and goal as visited
    for (int i = 0; i < 2; i++) {
        if (start[i] == goal[i]) {
            start_visited = i;
            break;
        }
    }

    for (int i = 0; i < 2; i++) {
        if (goal[i] == start[i]) {
            goal_visited = i;
            break;
        }
    }

    // Mark start and goal as visited in grid
    grid[start[0]][start[1]] = start_visited;
    grid[goal[0]][goal[1]] = goal_visited;

    // Mark all other cells as not visited
    for (int i = 0; i < grid_size; i++) {
        for (int j = 0; j < grid_size; j++) {
            grid[i][j] = 0;
        }
    }

    // Add start to queue
    queue[queue_size] = 0;
    queue_size++;

    // Run BFS until queue is empty
    while (queue_size > 0) {
        // Get front of queue
        int current = queue[0];
        queue[0] = queue[queue_size - 1];
        queue_size--;

        // Check if current is goal
        if (current == goal_visited) {
            // Create path
            int path[100];
            int current_x = current / 10;
            int current_y = current % 10;
            int next_x = grid[current_x][current_y];
            while (next_x!= start_visited) {
                path[queue_size] = next_x;
                next_x = grid[next_x / 10][next_x % 10];
                queue_size++;
            }
            path[queue_size] = start_visited;
            queue_size++;

            // Print path
            printf("Path from (%d, %d) to (%d, %d):\n", start[0], start[1], goal[0], goal[1]);
            for (int i = 0; i < queue_size; i++) {
                printf("%d, %d\n", path[i / 10], path[i % 10]);
            }
            return true;
        }

        // Check if current is valid
        if (!is_valid(current / 10, current % 10)) {
            continue;
        }

        // Check if current has been visited
        for (int i = 0; i < 2; i++) {
            if (grid[current / 10][current % 10] == i) {
                continue;
            }
        }

        // Mark current as visited
        grid[current / 10][current % 10] = 1;

        // Add neighbors to queue
        int next_x = current / 10;
        int next_y = current % 10;
        if (next_x > 0 && grid[next_x - 1][next_y] == 0) {
            queue[queue_size] = grid[next_x - 1][next_y];
            queue_size++;
        }
        if (next_x < 9 && grid[next_x + 1][next_y] == 0) {
            queue[queue_size] = grid[next_x + 1][next_y];
            queue_size++;
        }
        if (next_y > 0 && grid[next_x][next_y - 1] == 0) {
            queue[queue_size] = grid[next_x][next_y - 1];
            queue_size++;
        }
        if (next_y < 9 && grid[next_x][next_y + 1] == 0) {
            queue[queue_size] = grid[next_x][next_y + 1];
            queue_size++;
        }
    }

    // No path found
    return false;
}

int main() {
    // Define grid
    int grid[10][10] = {
        {1, 1, 0, 1, 1, 1, 0, 1, 1},
        {1, 1, 0, 1, 1, 1, 0, 1, 1},
        {1, 1, 0, 1, 1, 1, 0, 1, 1},
        {1, 1, 0, 1, 1, 1, 0, 1, 1},
        {1, 1, 0, 1, 1, 1, 0, 1, 1},
        {1, 1, 0, 1, 1, 1, 0, 1, 1},
        {1, 1, 0, 1, 1, 1, 0, 1, 1},
        {1, 1, 0, 1, 1, 1, 0, 1, 1},
        {1, 1, 0, 1, 1, 1, 0, 1, 1}
    };

    // Define grid size
    int grid_size = 10;

    // Define start and goal coordinates
    int start[2] = {2, 2};
    int goal[2] = {8, 8};

    // Call find_path function
    if (find_path(start, goal, grid, grid_size)) {
        // Print path
        printf("Path found!\n");
    } else {
        // No path found
        printf("No path found.\n");
    }

    return 0;
}