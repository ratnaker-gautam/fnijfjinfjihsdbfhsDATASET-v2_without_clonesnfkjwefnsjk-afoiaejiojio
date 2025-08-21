//GEMINI-pro DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10

// Node struct
typedef struct node {
    int x, y;
    struct node *parent;
    float g, h, f;
} node;

// Node comparison function for priority queue
int node_compare(const void *a, const void *b) {
    const node *n1 = (const node *)a;
    const node *n2 = (const node *)b;
    return (int)(n1->f - n2->f);
}

// Create a new node
node *node_create(int x, int y) {
    node *n = (node *)malloc(sizeof(node));
    n->x = x;
    n->y = y;
    n->parent = NULL;
    n->g = n->h = n->f = 0;
    return n;
}

// Destroy a node
void node_destroy(node *n) {
    free(n);
}

// Initialize the grid
char grid[WIDTH][HEIGHT];
void grid_init() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            grid[x][y] = ' ';
        }
    }
}

// Print the grid
void grid_print() {
    for (int y = HEIGHT - 1; y >= 0; y--) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[x][y]);
        }
        printf("\n");
    }
}

// Set a block in the grid
void grid_set_block(int x, int y) {
    grid[x][y] = '#';
}

// Check if a block is open
bool grid_is_open(int x, int y) {
    return grid[x][y] == ' ';
}

// Check if a node is valid
bool node_is_valid(node *n) {
    return (n->x >= 0 && n->x < WIDTH) && (n->y >= 0 && n->y < HEIGHT) && grid_is_open(n->x, n->y);
}

// Calculate the distance between two nodes
float node_distance(node *n1, node *n2) {
    return sqrtf((n1->x - n2->x) * (n1->x - n2->x) + (n1->y - n2->y) * (n1->y - n2->y));
}

// Calculate the heuristic cost to the goal
float node_heuristic(node *n, node *goal) {
    return node_distance(n, goal);
}

// Calculate the g cost
float node_g_cost(node *n, node *parent) {
    return node_distance(n, parent) + parent->g;
}

// Calculate the f cost
float node_f_cost(node *n, node *goal) {
    return n->g + node_heuristic(n, goal);
}

// A* algorithm
node *a_star(node *start, node *goal) {
    // Create the priority queue
    node **queue = (node **)malloc(WIDTH * HEIGHT * sizeof(node *));
    int queue_size = 0;

    // Add the start node to the queue
    queue[queue_size++] = start;

    // While the queue is not empty
    while (queue_size > 0) {
        // Get the node with the lowest f cost
        node *current = queue[0];
        for (int i = 1; i < queue_size; i++) {
            if (queue[i]->f < current->f) {
                current = queue[i];
            }
        }

        // Remove the node from the queue
        for (int i = 0; i < queue_size; i++) {
            if (queue[i] == current) {
                queue_size--;
                for (int j = i; j < queue_size; j++) {
                    queue[j] = queue[j + 1];
                }
                break;
            }
        }

        // If the current node is the goal, return it
        if (current->x == goal->x && current->y == goal->y) {
            return current;
        }

        // For each of the current node's neighbors
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                // If the neighbor is valid
                node *neighbor = node_create(current->x + dx, current->y + dy);
                if (node_is_valid(neighbor)) {
                    // Calculate the g cost to the neighbor
                    float g_cost = node_g_cost(neighbor, current);

                    // If the g cost is lower than the neighbor's current g cost
                    if (g_cost < neighbor->g) {
                        // Set the neighbor's parent to the current node
                        neighbor->parent = current;

                        // Set the neighbor's g cost
                        neighbor->g = g_cost;

                        // Set the neighbor's h cost
                        neighbor->h = node_heuristic(neighbor, goal);

                        // Set the neighbor's f cost
                        neighbor->f = node_f_cost(neighbor, goal);

                        // Add the neighbor to the queue
                        queue[queue_size++] = neighbor;
                    }
                }
                node_destroy(neighbor);
            }
        }
    }

    // Free the queue
    free(queue);

    // Return NULL if no path was found
    return NULL;
}

// Main function
int main() {
    // Initialize the grid
    grid_init();

    // Set some blocks in the grid
    grid_set_block(2, 3);
    grid_set_block(4, 5);

    // Print the grid
    grid_print();

    // Create the start and goal nodes
    node *start = node_create(0, 0);
    node *goal = node_create(WIDTH - 1, HEIGHT - 1);

    // Find the path
    node *path = a_star(start, goal);

    // Print the path
    if (path != NULL) {
        while (path != NULL) {
            grid[path->x][path->y] = '*';
            path = path->parent;
        }
        grid_print();
    } else {
        printf("No path found.\n");
    }

    // Destroy the start and goal nodes
    node_destroy(start);
    node_destroy(goal);

    // Destroy the path
    while (path != NULL) {
        node *next = path->parent;
        node_destroy(path);
        path = next;
    }

    return 0;
}