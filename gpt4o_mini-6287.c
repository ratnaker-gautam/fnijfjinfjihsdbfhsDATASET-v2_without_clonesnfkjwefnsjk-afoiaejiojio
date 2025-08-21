//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '1'
#define PATH '0'
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Position;

// Function to initialize the maze
void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Set everything to walls
            maze[i][j] = WALL;
        }
    }
}

// Function to generate the maze using Recursive Backtracking
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}}; // Right, Down, Left, Up
    maze[y][x] = PATH;

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int tmp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[r][0];
        directions[i][1] = directions[r][1];
        directions[r][0] = tmp[0];
        directions[r][1] = tmp[1];
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0] * 2;
        int ny = y + directions[i][1] * 2;

        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && maze[ny][nx] == WALL) {
            maze[y + directions[i][1]][x + directions[i][0]] = PATH; // Remove wall
            generateMaze(maze, nx, ny); // Recur
        }
    }
}

// Function to print the maze
void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

// Function to add start and end points
void addStartEnd(char maze[HEIGHT][WIDTH]) {
    maze[1][1] = START; // Starting point
    maze[HEIGHT - 2][WIDTH - 2] = END; // Ending point
}

int main() {
    srand(time(0)); // Seed for random number generation
    char maze[HEIGHT][WIDTH];

    // Initialize, generate and finalize the maze
    initializeMaze(maze);
    generateMaze(maze, 1, 1); // Start generating from (1, 1)
    addStartEnd(maze);

    printf("Generated Maze:\n");
    printMaze(maze); // Print the generated maze

    return 0;
}