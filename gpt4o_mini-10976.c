//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions for moving in the maze
const int dir[4][2] = {
    {0, 2},  // Down
    {2, 0},  // Right
    {0, -2}, // Up
    {-2, 0}  // Left
};

// Maze grid
char maze[HEIGHT][WIDTH];

// Helper function to check if position is valid and within bounds
int is_valid(int x, int y) {
    return (x > 0 && y > 0 && x < HEIGHT && y < WIDTH && maze[x][y] == ' ');
}

// Function to carve a maze using depth-first search
void carve_path(int x, int y) {
    int new_x, new_y, random_dir[4], temp;

    // Shuffle directions to randomize maze generation
    for (int i = 0; i < 4; i++) {
        random_dir[i] = i;
    }
    for (int i = 3; i > 0; i--) {
        temp = random_dir[i];
        int j = rand() % (i + 1);
        random_dir[i] = random_dir[j];
        random_dir[j] = temp;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int dir_index = random_dir[i];
        new_x = x + dir[dir_index][0];
        new_y = y + dir[dir_index][1];

        if (is_valid(new_x, new_y)) {
            // Carve the path
            maze[x + dir[dir_index][0] / 2][y + dir[dir_index][1] / 2] = ' ';
            maze[new_x][new_y] = ' ';
            carve_path(new_x, new_y);
        }
    }
}

// Function to initialize the maze
void initialize_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = '#'; // Wall
            } else {
                maze[i][j] = ' '; // Path
            }
        }
    }
    maze[1][1] = ' '; // Start point
}

// Function to print the maze
void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

// Main function
int main() {
    srand(time(NULL));
    initialize_maze();
    carve_path(1, 1);
    print_maze();
    
    return 0;
}