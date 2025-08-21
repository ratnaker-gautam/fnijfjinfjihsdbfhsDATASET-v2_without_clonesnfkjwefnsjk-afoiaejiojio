//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the grid size
#define GRID_SIZE 10

// Define the grid
int grid[GRID_SIZE][GRID_SIZE];

// Define the start and end points
int start_x, start_y, end_x, end_y;

// Define the queue
struct queue {
    int x, y;
    struct queue *next;
};

struct queue *head, *tail;

// Function to initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

// Function to add an obstacle to the grid
void add_obstacle(int x, int y) {
    grid[x][y] = 1;
}

// Function to set the start point
void set_start(int x, int y) {
    start_x = x;
    start_y = y;
}

// Function to set the end point
void set_end(int x, int y) {
    end_x = x;
    end_y = y;
}

// Function to enqueue a point
void enqueue(int x, int y) {
    struct queue *new_node = malloc(sizeof(struct queue));
    new_node->x = x;
    new_node->y = y;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
        tail = new_node;
    } else {
        tail->next = new_node;
        tail = new_node;
    }
}

// Function to dequeue a point
struct queue *dequeue() {
    if (head == NULL) {
        return NULL;
    }

    struct queue *temp = head;
    head = head->next;

    return temp;
}

// Function to check if a point is valid
int is_valid(int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y] == 0;
}

// Function to find the shortest path using BFS
int bfs() {
    // Initialize the distance grid
    int distance[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            distance[i][j] = -1;
        }
    }

    // Enqueue the start point
    enqueue(start_x, start_y);
    distance[start_x][start_y] = 0;

    // While the queue is not empty
    while (head != NULL) {
        // Dequeue the next point
        struct queue *current = dequeue();

        // Check if the current point is the end point
        if (current->x == end_x && current->y == end_y) {
            return distance[current->x][current->y];
        }

        // For each neighbor of the current point
        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                // Check if the neighbor is valid
                if (is_valid(current->x + dx, current->y + dy)) {
                    // Enqueue the neighbor
                    enqueue(current->x + dx, current->y + dy);
                    distance[current->x + dx][current->y + dy] = distance[current->x][current->y] + 1;
                }
            }
        }
    }

    // No path found
    return -1;
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the grid
    init_grid();

    // Add obstacles to the grid
    add_obstacle(2, 2);
    add_obstacle(3, 3);
    add_obstacle(4, 4);

    // Set the start and end points
    set_start(0, 0);
    set_end(GRID_SIZE - 1, GRID_SIZE - 1);

    // Find the shortest path using BFS
    int shortest_path = bfs();

    // Print the grid
    print_grid();

    // Print the shortest path
    printf("Shortest path: %d\n", shortest_path);

    return 0;
}