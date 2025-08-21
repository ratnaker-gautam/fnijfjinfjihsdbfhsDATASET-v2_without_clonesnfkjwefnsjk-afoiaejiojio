//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21  // Width of the maze (must be odd)
#define HEIGHT 21 // Height of the maze (must be odd)

char maze[HEIGHT][WIDTH];

// Directions: right, down, left, up
int dir_x[4] = {2, 0, -2, 0};
int dir_y[4] = {0, 2, 0, -2};

// Function prototypes
void initialize_maze();
void generate_maze(int x, int y);
void print_maze();
int is_valid(int x, int y);

int main() {
    srand(time(NULL));   // Seed for random number generation
    initialize_maze();   // Initialize the maze with walls

    // Start generating the maze from the starting point
    generate_maze(1, 1); // Start at (1,1)

    print_maze();        // Display the generated maze
    return 0;
}

void initialize_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#'; // Fill the maze with walls
        }
    }
}

void generate_maze(int x, int y) {
    maze[y][x] = ' '; // Set the current cell as a path

    // Shuffle the directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp_x = dir_x[i];
        int temp_y = dir_y[i];
        dir_x[i] = dir_x[r];
        dir_y[i] = dir_y[r];
        dir_x[r] = temp_x;
        dir_y[r] = temp_y;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dir_x[i]; // New position x
        int ny = y + dir_y[i]; // New position y

        // Check if the new position is valid and within bounds
        if (is_valid(nx, ny)) {
            maze[y + (ny - y) / 2][x + (nx - x) / 2] = ' '; // Create a path to the new cell
            generate_maze(nx, ny); // Recursively generate from the new cell
        }
    }
}

int is_valid(int x, int y) {
    // Check if the position is within bounds and if it is a wall
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT && maze[y][x] == '#');
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]); // Print each character of the maze
        }
        printf("\n");
    }
}