//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Node structure
typedef struct Node {
    int x;
    int y;
    struct Node *parent;
} Node;

// Queue structure
typedef struct Queue {
    Node *nodes[MAX_SIZE];
    int head;
    int tail;
} Queue;

// Initialize the queue
void queue_init(Queue *queue) {
    queue->head = 0;
    queue->tail = 0;
}

// Enqueue a node
void queue_enqueue(Queue *queue, Node *node) {
    queue->nodes[queue->tail++] = node;
}

// Dequeue a node
Node *queue_dequeue(Queue *queue) {
    return queue->nodes[queue->head++];
}

// Is the queue empty?
int queue_is_empty(Queue *queue) {
    return queue->head == queue->tail;
}

// Create a new node
Node *node_create(int x, int y, Node *parent) {
    Node *node = malloc(sizeof(Node));
    node->x = x;
    node->y = y;
    node->parent = parent;
    return node;
}

// Find the path from the start node to the end node
Node *find_path(int grid[MAX_SIZE][MAX_SIZE], int start_x, int start_y, int end_x, int end_y) {
    // Initialize the queue
    Queue queue;
    queue_init(&queue);

    // Create the start node
    Node *start_node = node_create(start_x, start_y, NULL);

    // Enqueue the start node
    queue_enqueue(&queue, start_node);

    // While the queue is not empty
    while (!queue_is_empty(&queue)) {
        // Dequeue the next node
        Node *current_node = queue_dequeue(&queue);

        // Check if the current node is the end node
        if (current_node->x == end_x && current_node->y == end_y) {
            return current_node;
        }

        // Get the neighbors of the current node
        int neighbors[4][2] = {{current_node->x - 1, current_node->y}, {current_node->x + 1, current_node->y}, {current_node->x, current_node->y - 1}, {current_node->x, current_node->y + 1}};

        // For each neighbor
        for (int i = 0; i < 4; i++) {
            // Get the neighbor's coordinates
            int x = neighbors[i][0];
            int y = neighbors[i][1];

            // Check if the neighbor is valid
            if (x >= 0 && x < MAX_SIZE && y >= 0 && y < MAX_SIZE && grid[x][y] == 0) {
                // Create the neighbor node
                Node *neighbor_node = node_create(x, y, current_node);

                // Enqueue the neighbor node
                queue_enqueue(&queue, neighbor_node);
            }
        }
    }

    // Return NULL if no path was found
    return NULL;
}

// Print the path from the start node to the end node
void print_path(Node *node) {
    // Print the node's coordinates
    printf("(%d, %d)", node->x, node->y);

    // If the node has a parent, print the parent's coordinates
    if (node->parent != NULL) {
        print_path(node->parent);
    }
}

// Main function
int main() {
    // Create the grid
    int grid[MAX_SIZE][MAX_SIZE] = {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };

    // Find the path from the start node to the end node
    Node *path = find_path(grid, 0, 0, 4, 4);

    // Print the path
    if (path != NULL) {
        print_path(path);
    } else {
        printf("No path found.");
    }

    return 0;
}