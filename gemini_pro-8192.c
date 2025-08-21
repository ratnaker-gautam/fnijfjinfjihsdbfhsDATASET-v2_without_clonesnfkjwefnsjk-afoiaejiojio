//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50

int maze[HEIGHT][WIDTH];

void generate_maze() {
    // Initialize the maze to all walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }

    // Create a stack to store the cells that need to be visited
    int stack[HEIGHT * WIDTH];
    int top = 0;

    // Push the starting cell to the stack
    stack[top++] = rand() % WIDTH + (rand() % HEIGHT) * WIDTH;

    // While the stack is not empty, pop a cell and carve a path to a neighbor
    while (top > 0) {
        // Pop the top cell from the stack
        int cell = stack[--top];

        // Get the coordinates of the cell
        int x = cell % WIDTH;
        int y = cell / WIDTH;

        // Check if the cell has any unvisited neighbors
        int unvisited_neighbors = 0;
        if (x > 0 && maze[y][x - 1] == 1) unvisited_neighbors++;
        if (y > 0 && maze[y - 1][x] == 1) unvisited_neighbors++;
        if (x < WIDTH - 1 && maze[y][x + 1] == 1) unvisited_neighbors++;
        if (y < HEIGHT - 1 && maze[y + 1][x] == 1) unvisited_neighbors++;

        // If there are unvisited neighbors, choose one randomly and carve a path to it
        if (unvisited_neighbors > 0) {
            int neighbor = rand() % unvisited_neighbors;

            // Carve a path to the neighbor
            if (neighbor == 0 && x > 0) {
                maze[y][x - 1] = 0;
                stack[top++] = (y) * WIDTH + (x - 1);
            } else if (neighbor == 1 && y > 0) {
                maze[y - 1][x] = 0;
                stack[top++] = (y - 1) * WIDTH + (x);
            } else if (neighbor == 2 && x < WIDTH - 1) {
                maze[y][x + 1] = 0;
                stack[top++] = (y) * WIDTH + (x + 1);
            } else if (neighbor == 3 && y < HEIGHT - 1) {
                maze[y + 1][x] = 0;
                stack[top++] = (y + 1) * WIDTH + (x);
            }
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("#"); // Wall
            } else {
                printf(" "); // Path
            }
        }
        printf("\n");
    }
}

int main() {
    // Set the random seed
    srand(time(NULL));

    // Generate the maze
    generate_maze();

    // Print the maze
    print_maze();

    return 0;
}