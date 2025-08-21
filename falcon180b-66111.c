//Falcon-180B DATASET v1.0 Category: Educational ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the size of the maze
#define MAZE_SIZE 20

// Define the number of paths in the maze
#define NUM_PATHS 20

// Define the number of obstacles in the maze
#define NUM_OBSTACLES 10

// Define the size of each cell in the maze
#define CELL_SIZE 50

// Define the colors used in the maze
#define WALL_COLOR 0x000000
#define PATH_COLOR 0xFFFFFF
#define OBSTACLE_COLOR 0xFF0000

int maze[MAZE_SIZE][MAZE_SIZE]; // The maze
int path[NUM_PATHS][2]; // The paths in the maze
int obstacle[NUM_OBSTACLES][2]; // The obstacles in the maze

void generate_maze() {
    // Initialize the maze with walls
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = WALL_COLOR;
        }
    }

    // Randomly place paths in the maze
    for (int i = 0; i < NUM_PATHS; i++) {
        int x1 = rand() % MAZE_SIZE;
        int y1 = rand() % MAZE_SIZE;
        int x2 = rand() % MAZE_SIZE;
        int y2 = rand() % MAZE_SIZE;

        path[i][0] = x1;
        path[i][1] = y1;
        maze[x1][y1] = PATH_COLOR;
        maze[x2][y2] = PATH_COLOR;
    }

    // Randomly place obstacles in the maze
    for (int i = 0; i < NUM_OBSTACLES; i++) {
        int x = rand() % MAZE_SIZE;
        int y = rand() % MAZE_SIZE;

        obstacle[i][0] = x;
        obstacle[i][1] = y;
        maze[x][y] = OBSTACLE_COLOR;
    }
}

void draw_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%06X ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    draw_maze();

    return 0;
}