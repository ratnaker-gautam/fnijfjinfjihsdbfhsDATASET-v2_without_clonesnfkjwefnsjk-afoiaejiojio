//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20

int maze[HEIGHT][WIDTH];

void generateMaze() {
    // Set up the initial state of the maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 0;
        }
    }

    // Define the walls of the maze
    maze[0][0] = 1;
    maze[0][HEIGHT - 1] = 1;
    maze[WIDTH - 1][0] = 1;
    maze[WIDTH - 1][HEIGHT - 1] = 1;

    // Define the start and end points of the maze
    maze[0][0] = 2;
    maze[HEIGHT - 1][WIDTH - 1] = 2;

    // Randomly generate the path of the maze
    srand(time(NULL));
    int start = 0;
    int end = HEIGHT - 1;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                if (rand() % 2 == 0) {
                    maze[i][j] = 1;
                } else {
                    maze[i][j] = 2;
                }
            }
        }
    }

    // Draw the maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf(" ");
            } else if (maze[i][j] == 2) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    generateMaze();
    return 0;
}