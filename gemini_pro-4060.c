//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Dimensions of the maze
#define WIDTH 20
#define HEIGHT 20

// Possible directions to move in
enum direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

// Array representing the maze
int maze[HEIGHT][WIDTH];

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to initialize the maze
void init_maze() {
    // Set all cells to unvisited
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 0;
        }
    }

    // Create the starting cell
    maze[0][0] = 1;
}

// Function to carve a path through the maze
void carve_path(int x, int y) {
    // Choose a random direction to move in
    enum direction dir = rand_range(NORTH, WEST);

    // While there is a valid direction to move in
    while (dir != -1) {
        // Move in the chosen direction
        switch (dir) {
            case NORTH:
                if (y > 0 && maze[y - 1][x] == 0) {
                    maze[y - 1][x] = 1;
                    carve_path(x, y - 1);
                } else {
                    dir = -1;
                }
                break;
            case EAST:
                if (x < WIDTH - 1 && maze[y][x + 1] == 0) {
                    maze[y][x + 1] = 1;
                    carve_path(x + 1, y);
                } else {
                    dir = -1;
                }
                break;
            case SOUTH:
                if (y < HEIGHT - 1 && maze[y + 1][x] == 0) {
                    maze[y + 1][x] = 1;
                    carve_path(x, y + 1);
                } else {
                    dir = -1;
                }
                break;
            case WEST:
                if (x > 0 && maze[y][x - 1] == 0) {
                    maze[y][x - 1] = 1;
                    carve_path(x - 1, y);
                } else {
                    dir = -1;
                }
                break;
        }

        // If we can't move in any direction, choose a new random direction
        if (dir == -1) {
            dir = rand_range(NORTH, WEST);
        }
    }
}

// Function to print the maze
void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf(" ");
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

    // Initialize the maze
    init_maze();

    // Carve a path through the maze
    carve_path(0, 0);

    // Print the maze
    print_maze();

    return 0;
}