//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions for moving in the maze
const int DIRS[4][2] = {
    {0, 1},   // Right
    {1, 0},   // Down
    {0, -1},  // Left
    {-1, 0}   // Up
};

char maze[HEIGHT][WIDTH];

// Function to check if a cell is within the maze boundaries
int is_within_bounds(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1);
}

// Function to check if the cell is a wall
int is_wall(int x, int y) {
    return maze[y][x] == '#';
}

// Function to initialize the maze
void initialize_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // Wall
            } else {
                maze[y][x] = ' '; // Path
            }
        }
    }
}

// Function to shuffle directions to randomize path generation
void shuffle_directions(int directions[4][2]) {
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp_x = directions[i][0];
        int temp_y = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp_x;
        directions[j][1] = temp_y;
    }
}

// Recursive function to generate the maze using backtracking
void generate_maze(int x, int y) {
    shuffle_directions((int (*)[2])DIRS);

    for (int i = 0; i < 4; i++) {
        int nx = x + DIRS[i][0] * 2;
        int ny = y + DIRS[i][1] * 2;

        if (is_within_bounds(nx, ny) && is_wall(nx, ny)) {
            maze[y + DIRS[i][1]][x + DIRS[i][0]] = ' '; // Remove wall
            maze[ny][nx] = ' '; // Create a path
            generate_maze(nx, ny);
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

int main() {
    srand(time(NULL)); // Seed the random number generator

    initialize_maze();
    generate_maze(1, 1); // Start generating the maze from (1, 1)

    print_maze(); // Print the generated maze

    return 0;
}