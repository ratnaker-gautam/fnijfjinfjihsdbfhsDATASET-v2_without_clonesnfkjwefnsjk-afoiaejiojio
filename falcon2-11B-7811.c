//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ROWS 20
#define MAX_COLS 20
#define WIDTH 50
#define HEIGHT 50
#define MARGIN 5

// Function to generate a random number between 0 and 1
double rand_double(void) {
    return (double)rand() / RAND_MAX;
}

// Function to create a maze using a recursive algorithm
void create_maze(int maze[MAX_ROWS][MAX_COLS], int r, int c, int n) {
    // If we've reached the end of the maze, we're done
    if (r == n && c == n)
        return;

    // Choose a random direction to expand in
    int dir = rand() % 4;
    if (dir == 0) {
        // Move down
        if (r + 1 < n && maze[r + 1][c] == 0) {
            maze[r][c] = 1;
            create_maze(maze, r + 1, c, n);
        }
    } else if (dir == 1) {
        // Move right
        if (c + 1 < n && maze[r][c + 1] == 0) {
            maze[r][c] = 1;
            create_maze(maze, r, c + 1, n);
        }
    } else if (dir == 2) {
        // Move up
        if (r - 1 >= 0 && maze[r - 1][c] == 0) {
            maze[r][c] = 1;
            create_maze(maze, r - 1, c, n);
        }
    } else if (dir == 3) {
        // Move left
        if (c - 1 >= 0 && maze[r][c - 1] == 0) {
            maze[r][c] = 1;
            create_maze(maze, r, c - 1, n);
        }
    }
}

// Function to print the maze to the console
void print_maze(int maze[MAX_ROWS][MAX_COLS]) {
    for (int r = 0; r < MAX_ROWS; r++) {
        for (int c = 0; c < MAX_COLS; c++) {
            if (maze[r][c] == 0)
                printf(".");
            else
                printf("#");
        }
        printf("\n");
    }
}

int main(void) {
    int maze[MAX_ROWS][MAX_COLS];
    srand(time(NULL));
    for (int r = 0; r < MAX_ROWS; r++) {
        for (int c = 0; c < MAX_COLS; c++) {
            maze[r][c] = 0;
        }
    }

    // Generate a maze by randomly placing walls and corridors
    for (int r = 0; r < MAX_ROWS - 1; r++) {
        for (int c = 0; c < MAX_COLS - 1; c++) {
            maze[r][c] = 1;
            create_maze(maze, r, c, MAX_ROWS);
        }
    }

    // Print the maze to the console
    printf("Generated maze:\n");
    print_maze(maze);

    return 0;
}