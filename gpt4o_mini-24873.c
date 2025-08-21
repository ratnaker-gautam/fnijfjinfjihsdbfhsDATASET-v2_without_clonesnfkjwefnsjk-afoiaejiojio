//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define CELL_EMPTY ' '
#define CELL_WALL '#'
#define CELL_PATH 'O'

// Directions (N, S, E, W)
int direction[4][2] = { {-2, 0}, {2, 0}, {0, -2}, {0, 2} };
int dir_idx[4] = { 0, 1, 2, 3 };

// Function to shuffle directions for random path creation
void shuffle(int *array, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

// Function to create the maze using DFS
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    maze[y][x] = CELL_EMPTY;
    
    int shuffled_idx[4] = {0, 1, 2, 3};
    shuffle(shuffled_idx, 4);
    
    for (int i = 0; i < 4; i++) {
        int dir = shuffled_idx[i];
        int new_x = x + direction[dir][0];
        int new_y = y + direction[dir][1];
        
        if (new_x > 0 && new_x < WIDTH - 1 && new_y > 0 && new_y < HEIGHT - 1 && 
            maze[new_y][new_x] == CELL_WALL) {
            maze[y + direction[dir][1] / 2][x + direction[dir][0] / 2] = CELL_EMPTY;
            generateMaze(maze, new_x, new_y);
        }
    }
}

// Function to initialize the maze with walls
void initMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 1 && y % 2 == 1) {
                maze[y][x] = CELL_EMPTY;
            } else {
                maze[y][x] = CELL_WALL;
            }
        }
    }
}

// Function to print the maze
void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    
    char maze[HEIGHT][WIDTH];
    initMaze(maze);
    
    // Start maze generation from a random position
    generateMaze(maze, 1, 1);

    printf("Generated Maze:\n");
    printMaze(maze);

    return 0;
}