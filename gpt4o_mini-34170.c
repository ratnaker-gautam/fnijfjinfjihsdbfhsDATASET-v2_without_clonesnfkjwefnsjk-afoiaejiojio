//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

char maze[HEIGHT][WIDTH];

// Directions: [up, down, left, right]
Point directions[4] = {{-2, 0}, {2, 0}, {0, -2}, {0, 2}};

// Function to check if a point is within the maze boundaries
int is_in_bounds(int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT);
}

// Function to check if a cell is a wall
int is_wall(int x, int y) {
    return maze[y][x] == WALL;
}

// Recursive function for maze generation
void generate_maze(int x, int y) {
    maze[y][x] = PATH; // Mark the current cell as a path

    // Randomize the order of directions
    for (int i = 0; i < 4; ++i) {
        int j = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    // Visit all neighboring cells
    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i].x;
        int ny = y + directions[i].y;
        int wall_x = x + directions[i].x / 2;
        int wall_y = y + directions[i].y / 2;

        if (is_in_bounds(nx, ny) && is_wall(nx, ny)) {
            maze[wall_y][wall_x] = PATH; // Remove the wall
            generate_maze(nx, ny); // Recur to the next cell
        }
    }
}

// Function to print the maze to the console
void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

// Simple function to initialize the maze with walls
void initialize_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = WALL;
            }
        }
    }
}

// Main function to drive the maze generation
int main() {
    srand(time(NULL)); // Seed for randomness
    initialize_maze(); // Prepare the maze structure
    generate_maze(1, 1); // Start maze generation from point (1, 1)

    printf("Generated Maze:\n");
    print_maze(); // Output the maze for the player to see

    return 0;
}