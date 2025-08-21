//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

#define EMPTY ' '
#define WALL  '#'
#define START 'S'
#define END   'E'

// Directions for maze generation
int dir[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

// Function to initialize the maze
void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = EMPTY;
                visited[y][x] = 0;
            }
        }
    }
    maze[1][1] = START; // Start point
    maze[HEIGHT - 2][WIDTH - 2] = END; // End point
}

// Function to check if a cell can be visited
int canVisit(int y, int x) {
    return (y > 0 && y < HEIGHT && x > 0 && x < WIDTH && 
            maze[y][x] == EMPTY && !visited[y][x]);
}

// Recursive function to generate maze
void generateMaze(int y, int x) {
    visited[y][x] = 1; // Mark cell as visited
    
    // Randomize directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = dir[i][0];
        dir[i][0] = dir[r][0];
        dir[r][0] = temp;

        temp = dir[i][1];
        dir[i][1] = dir[r][1];
        dir[r][1] = temp;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int newY = y + dir[i][0] * 2;
        int newX = x + dir[i][1] * 2;

        if (canVisit(newY, newX)) {
            maze[y + dir[i][0]][x + dir[i][1]] = EMPTY; // Remove wall
            generateMaze(newY, newX); // Recur
        }
    }
}

// Function to print the maze
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(0)); // Seed random number generator
    initializeMaze();
    generateMaze(1, 1); // Start generating from (1, 1)

    // Display the generated maze
    printMaze();

    return 0;
}