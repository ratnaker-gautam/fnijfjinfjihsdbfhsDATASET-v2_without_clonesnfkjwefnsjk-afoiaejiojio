//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Donald Knuth
// Procedurally Generated Maze Program in a Donald Knuth style
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

void generate_maze(int maze[WIDTH][HEIGHT]) {
    int i, j, k;
    int row, col;
    int num_walls = WIDTH * HEIGHT / 2;
    int wall[num_walls];

    // Initialize the maze
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            maze[i][j] = 1;
        }
    }

    // Place the walls
    for (k = 0; k < num_walls; k++) {
        do {
            row = rand() % WIDTH;
            col = rand() % HEIGHT;
        } while (maze[row][col] == 0);
        maze[row][col] = 0;
        wall[k] = row * HEIGHT + col;
    }

    // Remove walls
    for (k = 0; k < num_walls; k++) {
        row = wall[k] / HEIGHT;
        col = wall[k] % HEIGHT;
        if (row > 0 && maze[row - 1][col] == 1) {
            maze[row - 1][col] = 0;
        }
        if (row < WIDTH - 1 && maze[row + 1][col] == 1) {
            maze[row + 1][col] = 0;
        }
        if (col > 0 && maze[row][col - 1] == 1) {
            maze[row][col - 1] = 0;
        }
        if (col < HEIGHT - 1 && maze[row][col + 1] == 1) {
            maze[row][col + 1] = 0;
        }
    }
}

int main() {
    int maze[WIDTH][HEIGHT];
    srand(time(NULL));
    generate_maze(maze);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
    return 0;
}