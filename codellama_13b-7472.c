//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: Cryptic
// C Percolation Simulator in Cryptic Style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_ITERATIONS 10000

// Define a struct to represent a node in the grid
struct node {
    int x;
    int y;
    int status; // 0 = unvisited, 1 = visited, 2 = percolated
};

// Define a struct to represent the grid
struct grid {
    struct node nodes[MAX_SIZE][MAX_SIZE];
};

// Function to initialize the grid
void init_grid(struct grid* grid) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            grid->nodes[i][j].x = i;
            grid->nodes[i][j].y = j;
            grid->nodes[i][j].status = 0;
        }
    }
}

// Function to check if a node is within the grid
int in_grid(struct grid* grid, struct node* node) {
    return (node->x >= 0 && node->x < MAX_SIZE && node->y >= 0 && node->y < MAX_SIZE);
}

// Function to check if a node is unvisited
int is_unvisited(struct grid* grid, struct node* node) {
    return (grid->nodes[node->x][node->y].status == 0);
}

// Function to check if a node is percolated
int is_percolated(struct grid* grid, struct node* node) {
    return (grid->nodes[node->x][node->y].status == 2);
}

// Function to mark a node as visited
void mark_visited(struct grid* grid, struct node* node) {
    grid->nodes[node->x][node->y].status = 1;
}

// Function to mark a node as percolated
void mark_percolated(struct grid* grid, struct node* node) {
    grid->nodes[node->x][node->y].status = 2;
}

// Function to simulate a random walk on the grid
void simulate_walk(struct grid* grid) {
    // Initialize the grid
    init_grid(grid);

    // Randomly choose a starting node
    struct node start;
    start.x = rand() % MAX_SIZE;
    start.y = rand() % MAX_SIZE;

    // Initialize the queue of nodes to visit
    struct node queue[MAX_SIZE * MAX_SIZE];
    int queue_size = 0;

    // Add the starting node to the queue
    queue[queue_size].x = start.x;
    queue[queue_size].y = start.y;
    queue_size++;

    // Loop until the queue is empty
    while (queue_size > 0) {
        // Pop a node from the queue
        struct node node = queue[queue_size - 1];
        queue_size--;

        // Check if the node is percolated
        if (is_percolated(grid, &node)) {
            // If the node is percolated, mark it as such
            mark_percolated(grid, &node);

            // Continue the simulation
            continue;
        }

        // Check if the node is unvisited
        if (is_unvisited(grid, &node)) {
            // If the node is unvisited, mark it as visited
            mark_visited(grid, &node);

            // Add the node's neighbors to the queue
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    struct node neighbor;
                    neighbor.x = node.x + i;
                    neighbor.y = node.y + j;

                    if (in_grid(grid, &neighbor) && is_unvisited(grid, &neighbor)) {
                        queue[queue_size].x = neighbor.x;
                        queue[queue_size].y = neighbor.y;
                        queue_size++;
                    }
                }
            }
        }
    }
}

// Function to print the grid
void print_grid(struct grid* grid) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (grid->nodes[i][j].status == 0) {
                printf("   ");
            } else if (grid->nodes[i][j].status == 1) {
                printf(" X ");
            } else if (grid->nodes[i][j].status == 2) {
                printf(" O ");
            }
        }
        printf("\n");
    }
}

// Function to run the simulation
int main() {
    // Initialize the grid
    struct grid grid;

    // Simulate a random walk on the grid
    simulate_walk(&grid);

    // Print the grid
    print_grid(&grid);

    return 0;
}