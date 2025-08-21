//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

// Constants
#define GRID_SIZE 10
#define NUM_TRIALS 1000

// Data structures
typedef struct {
    int row;
    int col;
} Coord;

typedef struct {
    Coord *coords;
    int size;
    int capacity;
} Queue;

// Function prototypes
void init_queue(Queue *queue);
void enqueue(Queue *queue, Coord coord);
Coord dequeue(Queue *queue);
bool is_empty(Queue *queue);

bool is_valid_coord(Coord coord);
bool is_open(int grid[GRID_SIZE][GRID_SIZE], Coord coord);
bool is_percolated(int grid[GRID_SIZE][GRID_SIZE]);

void print_grid(int grid[GRID_SIZE][GRID_SIZE]);

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create grid
    int grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    // Run percolation trials
    int num_percolated = 0;
    for (int trial = 0; trial < NUM_TRIALS; trial++) {
        // Open random cells until percolation occurs
        while (!is_percolated(grid)) {
            // Get random coordinate
            Coord coord = {rand() % GRID_SIZE, rand() % GRID_SIZE};

            // Open cell if it is valid and not already open
            if (is_valid_coord(coord) && !is_open(grid, coord)) {
                grid[coord.row][coord.col] = 1;
            }
        }

        // Increment number of percolated trials
        num_percolated++;

        // Reset grid
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                grid[i][j] = 0;
            }
        }
    }

    // Print percolation probability
    printf("Percolation probability: %f\n", (double)num_percolated / NUM_TRIALS);

    return 0;
}

// Queue functions
void init_queue(Queue *queue) {
    queue->coords = malloc(sizeof(Coord) * 10);
    queue->size = 0;
    queue->capacity = 10;
}

void enqueue(Queue *queue, Coord coord) {
    // Resize queue if necessary
    if (queue->size == queue->capacity) {
        queue->capacity *= 2;
        queue->coords = realloc(queue->coords, sizeof(Coord) * queue->capacity);
    }

    // Add coordinate to queue
    queue->coords[queue->size++] = coord;
}

Coord dequeue(Queue *queue) {
    assert(queue->size > 0);

    // Return first coordinate in queue
    return queue->coords[queue->size--];
}

bool is_empty(Queue *queue) {
    return queue->size == 0;
}

// Percolation functions
bool is_valid_coord(Coord coord) {
    return coord.row >= 0 && coord.row < GRID_SIZE && coord.col >= 0 && coord.col < GRID_SIZE;
}

bool is_open(int grid[GRID_SIZE][GRID_SIZE], Coord coord) {
    return grid[coord.row][coord.col] == 1;
}

bool is_percolated(int grid[GRID_SIZE][GRID_SIZE]) {
    // Initialize queue
    Queue queue;
    init_queue(&queue);

    // Start breadth-first search from top row
    for (int i = 0; i < GRID_SIZE; i++) {
        if (is_open(grid, (Coord){0, i})) {
            enqueue(&queue, (Coord){0, i});
        }
    }

    // Perform breadth-first search
    while (!is_empty(&queue)) {
        // Get next coordinate from queue
        Coord coord = dequeue(&queue);

        // Check if coordinate is at the bottom row
        if (coord.row == GRID_SIZE - 1) {
            return true;
        }

        // Add adjacent coordinates to queue
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                // Skip current coordinate
                if (i == 0 && j == 0) {
                    continue;
                }

                // Get adjacent coordinate
                Coord adj_coord = {(coord.row + i + GRID_SIZE) % GRID_SIZE, (coord.col + j + GRID_SIZE) % GRID_SIZE};

                // Add coordinate to queue if it is valid and open
                if (is_valid_coord(adj_coord) && is_open(grid, adj_coord)) {
                    enqueue(&queue, adj_coord);
                }
            }
        }
    }

    return false;
}

// Debugging function
void print_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}