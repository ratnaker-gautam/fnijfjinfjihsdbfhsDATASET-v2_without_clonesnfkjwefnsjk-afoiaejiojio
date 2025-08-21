//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21  // Width of the maze, must be odd
#define HEIGHT 21 // Height of the maze, must be odd

char maze[HEIGHT][WIDTH];

// Direction vectors for moving in the maze
int dir[4][2] = {
    {1, 0},   // Down
    {0, 1},   // Right
    {-1, 0},  // Up
    {0, -1}   // Left
};

// Function to check if a cell is within maze bounds
int is_valid(int x, int y) {
    return (x > 0 && y > 0 && x < HEIGHT - 1 && y < WIDTH - 1);
}

// Function to generate a maze using recursive backtracking
void generate_maze(int x, int y) {
    int i, j, r;
    
    // Shuffle directions
    for (i = 0; i < 4; i++) {
        int temp = dir[i][0];
        dir[i][0] = dir[rand() % 4][0];
        dir[i][1] = dir[rand() % 4][1];
        dir[rand() % 4][0] = temp;
        dir[rand() % 4][1] = dir[i][1];
    }

    // Visit each direction
    for (i = 0; i < 4; i++) {
        int nx = x + dir[i][0] * 2;
        int ny = y + dir[i][1] * 2;

        if (is_valid(nx, ny) && maze[nx][ny] == ' ') {
            maze[x + dir[i][0]][y + dir[i][1]] = ' '; // Remove wall
            maze[nx][ny] = ' '; // Move to the cell
            generate_maze(nx, ny); // Recursive call
        }
    }
}

// Function to print the maze to the console
void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Main function to setup and generate the maze
int main() {
    // Initialize maze with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 1 && j % 2 == 1) {
                maze[i][j] = ' '; // Empty space for path
            } else {
                maze[i][j] = '#'; // Wall
            }
        }
    }

    srand(time(NULL)); // Seed random number generator
    maze[1][1] = ' '; // Start point
    generate_maze(1, 1); // Start maze generation

    print_maze(); // Display the generated maze

    return 0;
}