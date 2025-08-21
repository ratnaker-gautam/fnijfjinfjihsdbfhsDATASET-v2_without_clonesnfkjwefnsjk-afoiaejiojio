//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 10

// Define the start and end points
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

// Define the obstacles
#define OBSTACLE_X 3
#define OBSTACLE_Y 3

// Define the directions
#define UP 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3

// Define the path
#define PATH 0
#define VISITED 1

// Create the grid
int grid[GRID_SIZE][GRID_SIZE];

// Create the path
int path[GRID_SIZE][GRID_SIZE];

// Create the queue
typedef struct node {
    int x;
    int y;
    int direction;
} node;

node queue[GRID_SIZE * GRID_SIZE];

// Initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = PATH;
        }
    }

    // Add the obstacle
    grid[OBSTACLE_X][OBSTACLE_Y] = VISITED;
}

// Initialize the path
void init_path() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            path[i][j] = -1;
        }
    }
}

// Add a node to the queue
void enqueue(node n) {
    queue[queue[0].x] = n;
    queue[0].x++;
}

// Remove a node from the queue
node dequeue() {
    node n = queue[queue[0].x - 1];
    queue[0].x--;
    return n;
}

// Check if a node is valid
int is_valid(node n) {
    return n.x >= 0 && n.x < GRID_SIZE && n.y >= 0 && n.y < GRID_SIZE && grid[n.x][n.y] == PATH;
}

// Find the next node in the direction
node next_node(node n, int direction) {
    node next;
    switch (direction) {
        case UP:
            next.x = n.x - 1;
            next.y = n.y;
            break;
        case RIGHT:
            next.x = n.x;
            next.y = n.y + 1;
            break;
        case DOWN:
            next.x = n.x + 1;
            next.y = n.y;
            break;
        case LEFT:
            next.x = n.x;
            next.y = n.y - 1;
            break;
    }
    return next;
}

// Find the path from the start to the end
int find_path() {
    // Initialize the queue
    node start;
    start.x = START_X;
    start.y = START_Y;
    start.direction = UP;
    enqueue(start);

    // While the queue is not empty
    while (queue[0].x > 0) {
        // Dequeue the next node
        node n = dequeue();

        // Check if the node is the end
        if (n.x == END_X && n.y == END_Y) {
            return 1;
        }

        // Mark the node as visited
        grid[n.x][n.y] = VISITED;

        // Add the node to the path
        path[n.x][n.y] = n.direction;

        // Try all the directions
        for (int i = 0; i < 4; i++) {
            // Get the next node in the direction
            node next = next_node(n, i);

            // Check if the next node is valid
            if (is_valid(next)) {
                // Add the next node to the queue
                enqueue(next);
            }
        }
    }

    // No path found
    return 0;
}

// Print the path
void print_path() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (path[i][j] == -1) {
                printf(".");
            } else {
                printf("%d", path[i][j]);
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the grid
    init_grid();

    // Initialize the path
    init_path();

    // Find the path
    int found = find_path();

    // Print the path
    if (found) {
        print_path();
    } else {
        printf("No path found\n");
    }

    return 0;
}