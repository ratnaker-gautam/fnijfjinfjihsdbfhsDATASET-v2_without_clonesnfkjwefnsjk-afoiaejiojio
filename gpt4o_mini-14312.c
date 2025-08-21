//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

char maze[HEIGHT][WIDTH];

// Direction vectors for moving in the maze
int dx[4] = { 0, 1, 0, -1 };
int dy[4] = { 1, 0, -1, 0 };

// Function to check whether a cell can be carved
int is_valid(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1 && maze[y][x] == '#');
}

// Function to randomly shuffle the directions
void shuffle_directions(int *dir) {
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int t = dir[i];
        dir[i] = dir[r];
        dir[r] = t;
    }
}

// Function to carve a maze using recursive backtracking
void carve_maze(int x, int y) {
    maze[y][x] = ' '; // Mark the path
    int directions[] = { 0, 1, 2, 3 };
    shuffle_directions(directions);

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];
        int nx = x + (dx[dir] * 2);
        int ny = y + (dy[dir] * 2);

        if (is_valid(nx, ny)) {
            maze[y + dy[dir]][x + dx[dir]] = ' '; // Carve the wall
            carve_maze(nx, ny);
        }
    }
}

// Function to initialize the maze with walls
void initialize_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // Create walls
            } else {
                maze[y][x] = ' '; // Define empty space for paths
            }
        }
    }
}

// Function to print the maze
void print_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    initialize_maze(); // Initialize the maze with walls
    carve_maze(1, 1);  // Start carving from the first cell

    print_maze(); // Print the generated maze
    return 0;
}