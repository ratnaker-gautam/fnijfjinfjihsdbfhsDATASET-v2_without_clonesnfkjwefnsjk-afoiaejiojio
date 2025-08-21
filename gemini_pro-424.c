//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// Cell states
#define CELL_EMPTY 0
#define CELL_WALL 1
#define CELL_START 2
#define CELL_END 3
#define CELL_VISITED 4

// Direction constants
#define DIR_UP 0
#define DIR_RIGHT 1
#define DIR_DOWN 2
#define DIR_LEFT 3

// Grid dimensions
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// Grid cell
typedef struct {
    int state;
    int distance;
    int direction;
} Cell;

// Grid
Cell grid[GRID_WIDTH][GRID_HEIGHT];

// Path
int path[GRID_WIDTH * GRID_HEIGHT];
int path_length = 0;

// Queue
typedef struct {
    int x;
    int y;
} QueueItem;

QueueItem queue[GRID_WIDTH * GRID_HEIGHT];
int queue_front = 0;
int queue_rear = 0;

// Function to enqueue a cell
void enqueue(int x, int y) {
    queue[queue_rear].x = x;
    queue[queue_rear].y = y;
    queue_rear++;
}

// Function to dequeue a cell
QueueItem dequeue() {
    QueueItem item = queue[queue_front];
    queue_front++;
    return item;
}

// Function to initialize the grid
void initialize_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j].state = CELL_EMPTY;
            grid[i][j].distance = INT_MAX;
            grid[i][j].direction = -1;
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            switch (grid[i][j].state) {
                case CELL_EMPTY:
                    printf("  ");
                    break;
                case CELL_WALL:
                    printf("##");
                    break;
                case CELL_START:
                    printf("S ");
                    break;
                case CELL_END:
                    printf("E ");
                    break;
                case CELL_VISITED:
                    printf(". ");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to find a path from the start cell to the end cell using BFS
int find_path(int start_x, int start_y, int end_x, int end_y) {
    // Initialize the queue
    enqueue(start_x, start_y);

    // While the queue is not empty
    while (queue_front != queue_rear) {
        // Dequeue the next cell
        QueueItem item = dequeue();

        // If the cell is the end cell, we have found a path
        if (item.x == end_x && item.y == end_y) {
            return 1;
        }

        // Check the cell's neighbors
        for (int i = 0; i < 4; i++) {
            int neighbor_x = item.x + (i % 2 == 0 ? i - 1 : 0);
            int neighbor_y = item.y + (i % 2 == 1 ? i - 2 : 0);

            // If the neighbor is within the grid and is not a wall
            if (neighbor_x >= 0 && neighbor_x < GRID_WIDTH && neighbor_y >= 0 && neighbor_y < GRID_HEIGHT && grid[neighbor_x][neighbor_y].state != CELL_WALL) {
                // If the neighbor has not been visited
                if (grid[neighbor_x][neighbor_y].state == CELL_EMPTY) {
                    // Mark the neighbor as visited
                    grid[neighbor_x][neighbor_y].state = CELL_VISITED;

                    // Set the neighbor's distance
                    grid[neighbor_x][neighbor_y].distance = grid[item.x][item.y].distance + 1;

                    // Set the neighbor's direction
                    grid[neighbor_x][neighbor_y].direction = i;

                    // Enqueue the neighbor
                    enqueue(neighbor_x, neighbor_y);
                }
            }
        }
    }

    // No path was found
    return 0;
}

// Function to trace the path from the end cell to the start cell
void trace_path(int end_x, int end_y) {
    // Initialize the path length
    path_length = 0;

    // While the current cell is not the start cell
    while (end_x != -1 && end_y != -1) {
        // Add the current cell to the path
        path[path_length++] = grid[end_x][end_y].state;

        // Move to the previous cell
        int direction = grid[end_x][end_y].direction;
        end_x -= (direction % 2 == 0 ? direction - 1 : 0);
        end_y -= (direction % 2 == 1 ? direction - 2 : 0);
    }

    // Reverse the path
    for (int i = 0; i < path_length / 2; i++) {
        int temp = path[i];
        path[i] = path[path_length - i - 1];
        path[path_length - i - 1] = temp;
    }
}

// Main function
int main() {
    // Initialize the grid
    initialize_grid();

    // Set the start cell
    int start_x = 0;
    int start_y = 0;
    grid[start_x][start_y].state = CELL_START;

    // Set the end cell
    int end_x = GRID_WIDTH - 1;
    int end_y = GRID_HEIGHT - 1;
    grid[end_x][end_y].state = CELL_END;

    // Set some walls
    grid[3][3].state = CELL_WALL;
    grid[4][3].state = CELL_WALL;
    grid[5][3].state = CELL_WALL;

    // Find a path from the start cell to the end cell
    int found_path = find_path(start_x, start_y, end_x, end_y);

    // If a path was found
    if (found_path) {
        // Trace the path from the end cell to the start cell
        trace_path(end_x, end_y);

        // Print the path
        printf("Path:\n");
        for (int i = 0; i < path_length; i++) {
            printf("%d ", path[i]);
        }
        printf("\n");
    } else {
        // No path was found
        printf("No path found\n");
    }

    // Print the grid
    print_grid();

    return 0;
}