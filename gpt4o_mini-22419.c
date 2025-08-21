//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21 // Width of the maze (must be odd)
#define HEIGHT 21 // Height of the maze (must be odd)

char maze[HEIGHT][WIDTH];

// Directions: up, down, left, right
int dir[4][2] = {
    {-1, 0}, // up
    {1, 0},  // down
    {0, -1}, // left
    {0, 1}   // right
};

// To check if the position is within bounds and the cell is walls
int in_bounds(int x, int y) {
    return x > 0 && x < HEIGHT - 1 && y > 0 && y < WIDTH - 1;
}

// To check if the wall can be knocked down (must leave space for a passage)
int can_knock_down(int x, int y) {
    int count = 0;
    for (int i = 0; i < 4; i++) {
        int nx = x + dir[i][0];
        int ny = y + dir[i][1];

        if (in_bounds(nx, ny) && maze[nx][ny] == ' ') {
            count++;
        }
    }
    return count == 1; // Knock down if exactly one neighboring cell is empty
}

// Recursive backtracking to generate the maze
void generate_maze(int x, int y) {
    maze[x][y] = ' ';

    for (int i = 0; i < 4; i++) {
        int direction = rand() % 4;
        int nx = x + dir[direction][0] * 2; // Move two cells in chosen direction
        int ny = y + dir[direction][1] * 2;

        if (in_bounds(nx, ny) && maze[nx][ny] == '#') {
            maze[x + dir[direction][0]][y + dir[direction][1]] = ' '; // Knock down the wall
            generate_maze(nx, ny);
        }
    }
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

int main() {
    srand(time(NULL));

    // Initialize the maze with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#';
        }
    }

    // Start generating the maze from a random position
    int start_x = 2 * (rand() % (HEIGHT / 2)) + 1; // Ensure odd
    int start_y = 2 * (rand() % (WIDTH / 2)) + 1;  // Ensure odd
    generate_maze(start_x, start_y);

    // Print the generated maze
    print_maze();

    return 0;
}