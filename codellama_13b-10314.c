//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MIN_WALLS 20
#define MAX_WALLS 40

void generate_maze(char maze[WIDTH][HEIGHT]) {
    // Initialize the maze with no walls
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = ' ';
        }
    }

    // Generate random walls
    int num_walls = MIN_WALLS + rand() % (MAX_WALLS - MIN_WALLS + 1);
    for (int i = 0; i < num_walls; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        maze[x][y] = 'X';
    }

    // Remove walls that form loops
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j] == 'X') {
                // Check for loops
                if (i > 0 && maze[i - 1][j] == 'X') {
                    maze[i - 1][j] = ' ';
                }
                if (i < WIDTH - 1 && maze[i + 1][j] == 'X') {
                    maze[i + 1][j] = ' ';
                }
                if (j > 0 && maze[i][j - 1] == 'X') {
                    maze[i][j - 1] = ' ';
                }
                if (j < HEIGHT - 1 && maze[i][j + 1] == 'X') {
                    maze[i][j + 1] = ' ';
                }
            }
        }
    }
}

int main() {
    char maze[WIDTH][HEIGHT];
    generate_maze(maze);

    // Print the maze
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}