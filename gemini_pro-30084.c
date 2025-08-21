//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH  100
#define HEIGHT 100

// Directions
#define NORTH 0
#define EAST  1
#define SOUTH 2
#define WEST  3

// Cell states
#define VISITED 1
#define UNVISITED 0

// Maze array
int maze[WIDTH][HEIGHT];

// Stack for storing visited cells
int stack[WIDTH * HEIGHT];
int stack_ptr;

// Function to generate a random number between 0 and range-1
int rand_range(int range) {
    return rand() % range;
}

// Function to shuffle an array of integers
void shuffle(int *array, int size) {
    int i, j, temp;
    for (i = 0; i < size; i++) {
        j = rand_range(size);
        temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

// Function to initialize the maze
void init_maze() {
    int i, j;

    // Set all cells to unvisited
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            maze[i][j] = UNVISITED;
        }
    }

    // Initialize the stack
    stack_ptr = 0;
}

// Function to push a cell onto the stack
void push_stack(int x, int y) {
    stack[stack_ptr++] = x + y * WIDTH;
}

// Function to pop a cell from the stack
int pop_stack() {
    return stack[--stack_ptr];
}

// Function to generate a maze using Depth-First Search
void generate_maze() {
    int current_cell, next_cell, direction, x, y;

    // Initialize the maze
    init_maze();

    // Start at the top-left corner
    x = 0;
    y = 0;
    maze[x][y] = VISITED;
    push_stack(x, y);

    // While the stack is not empty
    while (stack_ptr > 0) {
        // Get the current cell from the stack
        current_cell = pop_stack();
        x = current_cell % WIDTH;
        y = current_cell / WIDTH;

        // Get a list of unvisited neighbors
        int neighbors[4];
        int num_neighbors = 0;
        if (x > 0 && maze[x - 1][y] == UNVISITED) {
            neighbors[num_neighbors++] = NORTH;
        }
        if (y > 0 && maze[x][y - 1] == UNVISITED) {
            neighbors[num_neighbors++] = EAST;
        }
        if (x < WIDTH - 1 && maze[x + 1][y] == UNVISITED) {
            neighbors[num_neighbors++] = SOUTH;
        }
        if (y < HEIGHT - 1 && maze[x][y + 1] == UNVISITED) {
            neighbors[num_neighbors++] = WEST;
        }

        // If there are no unvisited neighbors, continue
        if (num_neighbors == 0) {
            continue;
        }

        // Shuffle the list of neighbors
        shuffle(neighbors, num_neighbors);

        // Get the next unvisited neighbor
        direction = neighbors[0];

        // Move to the next cell
        switch (direction) {
            case NORTH:
                x--;
                break;
            case EAST:
                y--;
                break;
            case SOUTH:
                x++;
                break;
            case WEST:
                y++;
                break;
        }

        // Mark the next cell as visited
        maze[x][y] = VISITED;

        // Push the next cell onto the stack
        push_stack(x, y);
    }
}

// Function to print the maze
void print_maze() {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (maze[i][j] == VISITED) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}