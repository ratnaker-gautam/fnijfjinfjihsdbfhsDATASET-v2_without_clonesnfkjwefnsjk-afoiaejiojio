//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Maze dimensions
#define WIDTH 20
#define HEIGHT 10

// Wall characters
#define WALL '#'
#define SPACE ' '

// Function to generate a random number between two values
int rand_range(int min, int max) {
    return min + (rand() % (max - min + 1));
}

// Function to create the maze
void create_maze(char maze[HEIGHT][WIDTH]) {
    // Initialize the maze with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }

    // Create a stack to store the cells that have been visited
    int stack[WIDTH * HEIGHT];
    int top = 0;

    // Start at the top-left corner
    int x = 0;
    int y = 0;

    // While the stack is not empty
    while (top > 0) {
        // Get the next cell from the stack
        x = stack[top - 1] % WIDTH;
        y = stack[top - 1] / WIDTH;
        top--;

        // Mark the cell as visited
        maze[y][x] = SPACE;

        // Get a list of the unvisited neighbors of the current cell
        int neighbors[4];
        int num_neighbors = 0;
        if (x > 0 && maze[y][x - 1] == WALL) {
            neighbors[num_neighbors++] = y * WIDTH + x - 1;
        }
        if (x < WIDTH - 1 && maze[y][x + 1] == WALL) {
            neighbors[num_neighbors++] = y * WIDTH + x + 1;
        }
        if (y > 0 && maze[y - 1][x] == WALL) {
            neighbors[num_neighbors++] = (y - 1) * WIDTH + x;
        }
        if (y < HEIGHT - 1 && maze[y + 1][x] == WALL) {
            neighbors[num_neighbors++] = (y + 1) * WIDTH + x;
        }

        // If there are any unvisited neighbors
        if (num_neighbors > 0) {
            // Choose a random neighbor
            int neighbor = neighbors[rand_range(0, num_neighbors - 1)];

            // Add the neighbor to the stack
            stack[top++] = neighbor;

            // Remove the wall between the current cell and the neighbor
            if (neighbor - x == -1) {
                maze[y][x - 1] = SPACE;
            } else if (neighbor - x == 1) {
                maze[y][x + 1] = SPACE;
            } else if (neighbor - y == -WIDTH) {
                maze[y - 1][x] = SPACE;
            } else if (neighbor - y == WIDTH) {
                maze[y + 1][x] = SPACE;
            }
        }
    }
}

// Function to print the maze
void print_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the maze
    char maze[HEIGHT][WIDTH];
    create_maze(maze);

    // Print the maze
    print_maze(maze);

    return 0;
}