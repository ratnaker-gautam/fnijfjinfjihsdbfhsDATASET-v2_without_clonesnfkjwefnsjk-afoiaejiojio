//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_ROWS 10
#define NUM_COLS 10

#define WALL '#'
#define OPEN '.'
#define VISITED 'V'
#define PATH 'P'

// A linked list node to represent a path
struct Node {
    int row;
    int col;
    struct Node *next;
};

// A queue to represent a frontier of nodes to be visited
struct Queue {
    struct Node *front;
    struct Node *rear;
};

// A 2D grid to represent the map
char grid[NUM_ROWS][NUM_COLS];

// Function to create a new node
struct Node *create_node(int row, int col) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    node->row = row;
    node->col = col;
    node->next = NULL;
    return node;
}

// Function to create a new queue
struct Queue *create_queue() {
    struct Queue *queue = (struct Queue *)malloc(sizeof(struct Queue));
    queue->front = NULL;
    queue->rear = NULL;
    return queue;
}

// Function to enqueue a node into a queue
void enqueue(struct Queue *queue, struct Node *node) {
    if (queue->rear == NULL) {
        queue->front = node;
        queue->rear = node;
    } else {
        queue->rear->next = node;
        queue->rear = node;
    }
}

// Function to dequeue a node from a queue
struct Node *dequeue(struct Queue *queue) {
    if (queue->front == NULL) {
        return NULL;
    }

    struct Node *node = queue->front;
    queue->front = node->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    node->next = NULL;
    return node;
}

// Function to check if a node is valid
int is_valid(int row, int col) {
    return row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS && grid[row][col] != WALL;
}

// Function to find the path from the starting node to the destination node
struct Node *find_path(int start_row, int start_col, int dest_row, int dest_col) {
    // Create a visited array to keep track of visited nodes
    char visited[NUM_ROWS][NUM_COLS];
    memset(visited, 0, sizeof(visited));

    // Create a queue to store the frontier of nodes to be visited
    struct Queue *queue = create_queue();

    // Enqueue the starting node into the queue
    struct Node *node = create_node(start_row, start_col);
    enqueue(queue, node);

    // While the queue is not empty
    while (queue->front != NULL) {
        // Dequeue the front node from the queue
        node = dequeue(queue);

        // If the node is the destination node, return the node
        if (node->row == dest_row && node->col == dest_col) {
            return node;
        }

        // Mark the node as visited
        visited[node->row][node->col] = VISITED;

        // Check if the node has any valid neighbors
        if (is_valid(node->row - 1, node->col)) {
            // Enqueue the neighbor node into the queue
            struct Node *neighbor = create_node(node->row - 1, node->col);
            enqueue(queue, neighbor);
        }
        if (is_valid(node->row + 1, node->col)) {
            // Enqueue the neighbor node into the queue
            struct Node *neighbor = create_node(node->row + 1, node->col);
            enqueue(queue, neighbor);
        }
        if (is_valid(node->row, node->col - 1)) {
            // Enqueue the neighbor node into the queue
            struct Node *neighbor = create_node(node->row, node->col - 1);
            enqueue(queue, neighbor);
        }
        if (is_valid(node->row, node->col + 1)) {
            // Enqueue the neighbor node into the queue
            struct Node *neighbor = create_node(node->row, node->col + 1);
            enqueue(queue, neighbor);
        }
    }

    // If no path was found, return NULL
    return NULL;
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to main
int main() {
    // Initialize the grid
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            grid[i][j] = OPEN;
        }
    }

    // Set the walls
    grid[0][2] = WALL;
    grid[1][2] = WALL;
    grid[2][2] = WALL;
    grid[3][2] = WALL;
    grid[4][2] = WALL;

    // Set the starting and destination nodes
    int start_row = 0;
    int start_col = 0;
    int dest_row = NUM_ROWS - 1;
    int dest_col = NUM_COLS - 1;

    // Find the path
    struct Node *path = find_path(start_row, start_col, dest_row, dest_col);

    // Print the grid with the path
    if (path != NULL) {
        while (path != NULL) {
            grid[path->row][path->col] = PATH;
            path = path->next;
        }
    }

    print_grid();

    return 0;
}