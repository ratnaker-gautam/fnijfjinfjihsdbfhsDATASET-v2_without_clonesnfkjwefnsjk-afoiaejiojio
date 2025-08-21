//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 25

int maze[HEIGHT][WIDTH];

void init_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;  // 1 represents a wall
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j] == 1 ? '#' : ' ');
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));  // Initialize random number generator
    init_maze();

    // Create random paths through the maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1 && rand() % 2 == 0) {
                maze[i][j] = 0;  // 0 represents a path
                // Check if we can go up, down, left, or right
                if (i > 0 && maze[i - 1][j] == 1) {
                    maze[i - 1][j] = 0;
                } else if (i < HEIGHT - 1 && maze[i + 1][j] == 1) {
                    maze[i + 1][j] = 0;
                } else if (j > 0 && maze[i][j - 1] == 1) {
                    maze[i][j - 1] = 0;
                } else if (j < WIDTH - 1 && maze[i][j + 1] == 1) {
                    maze[i][j + 1] = 0;
                }
            }
        }
    }

    print_maze();

    return 0;
}