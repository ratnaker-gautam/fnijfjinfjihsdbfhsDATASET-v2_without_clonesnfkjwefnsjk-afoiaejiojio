//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the maze
#define WIDTH 20
#define HEIGHT 20

// Define the maze
char maze[WIDTH][HEIGHT];

// Function to fill the maze with walls
void fill_maze(int x, int y) {
    // Check the top wall
    if (x == 0 && y == 0) {
        maze[x][y] = '#';
        return;
    }

    // Check the right wall
    if (x == WIDTH - 1 && y == 0) {
        maze[x][y] = '#';
        return;
    }

    // Check the bottom wall
    if (x == WIDTH - 1 && y == HEIGHT - 1) {
        maze[x][y] = '#';
        return;
    }

    // Check the left wall
    if (x == 0 && y == HEIGHT - 1) {
        maze[x][y] = '#';
        return;
    }

    // If none of the walls are present, then fill the cell with a '.'
    maze[x][y] = '.';
}

// Function to print the maze
void print_maze() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to generate the maze
void generate_maze() {
    // Fill the maze with walls
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fill_maze(i, j);
        }
    }

    // Print the maze
    printf("Maze:\n");
    print_maze();
}

// Main function
int main() {
    // Generate the maze
    srand(time(NULL));
    generate_maze();

    return 0;
}