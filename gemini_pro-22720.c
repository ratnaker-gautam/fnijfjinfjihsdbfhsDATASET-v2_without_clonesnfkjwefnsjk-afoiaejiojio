//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 40

// Maze cell
typedef struct {
    bool visited;
    bool walls[4]; // North, East, South, West
} Cell;

// Maze
Cell maze[WIDTH][HEIGHT];

// Stack for backtracking
int stack[WIDTH * HEIGHT];
int stack_size = 0;

// Initialize the maze
void init_maze() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            maze[x][y].visited = false;
            for (int i = 0; i < 4; i++) {
                maze[x][y].walls[i] = true;
            }
        }
    }
}

// Push a cell onto the stack
void push(int x, int y) {
    stack[stack_size++] = x + y * WIDTH;
}

// Pop a cell from the stack
int pop() {
    return stack[--stack_size];
}

// Check if a cell is visited
bool is_visited(int x, int y) {
    return maze[x][y].visited;
}

// Get the unvisited neighbors of a cell
int get_unvisited_neighbors(int x, int y, int *neighbors) {
    int count = 0;
    if (!is_visited(x, y - 1)) { // North
        neighbors[count++] = x + (y - 1) * WIDTH;
    }
    if (!is_visited(x + 1, y)) { // East
        neighbors[count++] = x + 1 + y * WIDTH;
    }
    if (!is_visited(x, y + 1)) { // South
        neighbors[count++] = x + (y + 1) * WIDTH;
    }
    if (!is_visited(x - 1, y)) { // West
        neighbors[count++] = x - 1 + y * WIDTH;
    }
    return count;
}

// Generate the maze
void generate_maze() {
    // Start from a random cell
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    push(x, y);
    maze[x][y].visited = true;

    while (stack_size > 0) {
        // Get the current cell
        int cell = pop();
        x = cell % WIDTH;
        y = cell / WIDTH;

        // Get the unvisited neighbors of the current cell
        int neighbors[4];
        int num_neighbors = get_unvisited_neighbors(x, y, neighbors);

        if (num_neighbors > 0) {
            // Choose a random neighbor
            int neighbor = neighbors[rand() % num_neighbors];

            // Remove the wall between the current cell and the neighbor
            int dx = neighbor % WIDTH - x;
            int dy = neighbor / WIDTH - y;
            if (dx == -1) { // West
                maze[x][y].walls[3] = false;
                maze[neighbor % WIDTH][neighbor / WIDTH].walls[1] = false;
            } else if (dx == 1) { // East
                maze[x][y].walls[1] = false;
                maze[neighbor % WIDTH][neighbor / WIDTH].walls[3] = false;
            } else if (dy == -1) { // North
                maze[x][y].walls[0] = false;
                maze[neighbor % WIDTH][neighbor / WIDTH].walls[2] = false;
            } else if (dy == 1) { // South
                maze[x][y].walls[2] = false;
                maze[neighbor % WIDTH][neighbor / WIDTH].walls[0] = false;
            }

            // Push the neighbor onto the stack
            push(neighbor % WIDTH, neighbor / WIDTH);

            // Mark the neighbor as visited
            maze[neighbor % WIDTH][neighbor / WIDTH].visited = true;
        }
    }
}

// Print the maze
void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[x][y].walls[0]) { // North
                printf("+---");
            } else {
                printf("+   ");
            }
        }
        printf("+\n");

        for (int x = 0; x < WIDTH; x++) {
            if (maze[x][y].walls[3]) { // West
                printf("|   ");
            } else {
                printf("    ");
            }
            if (maze[x][y].walls[2]) { // South
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("|\n");
    }

    for (int x = 0; x < WIDTH; x++) {
        printf("+---");
    }
    printf("+\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the maze
    init_maze();

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}