//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Claude Shannon
/*
 * Unique C Procedurally Generated Maze example program in a Claude Shannon style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WALL 1
#define PATH 0

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to generate a random maze
void generate_maze(int maze[10][10]) {
    // Initialize the maze with all paths
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            maze[i][j] = PATH;
        }
    }

    // Set random walls
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (rand_range(0, 1)) {
                maze[i][j] = WALL;
            }
        }
    }
}

// Function to print the maze
void print_maze(int maze[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (maze[i][j] == PATH) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate a random maze
    int maze[10][10];
    generate_maze(maze);

    // Print the maze
    print_maze(maze);

    return 0;
}