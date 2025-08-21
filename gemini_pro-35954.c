//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Maze dimensions
#define WIDTH 25
#define HEIGHT 25

// Cell types
#define CELL_EMPTY 0
#define CELL_WALL 1
#define CELL_VISITED 2

// Directions
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Maze data structure
int maze[HEIGHT][WIDTH];

// Recursive function to generate the maze
void generateMaze(int x, int y) {
    // Mark the current cell as visited
    maze[y][x] = CELL_VISITED;

    // Shuffle the directions to visit in a random order
    int directions[4] = {NORTH, EAST, SOUTH, WEST};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    // Visit each direction in the shuffled order
    for (int i = 0; i < 4; i++) {
        int nx = x;
        int ny = y;

        // Get the next cell in the current direction
        switch (directions[i]) {
            case NORTH:
                ny--;
                break;
            case EAST:
                nx++;
                break;
            case SOUTH:
                ny++;
                break;
            case WEST:
                nx--;
                break;
        }

        // If the next cell is out of bounds or has already been visited, continue to the next direction
        if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT || maze[ny][nx] == CELL_VISITED) {
            continue;
        }

        // Remove the wall between the current cell and the next cell
        switch (directions[i]) {
            case NORTH:
                maze[y][x] &= ~CELL_WALL;
                maze[ny][nx] &= ~CELL_WALL << 2;
                break;
            case EAST:
                maze[y][x] &= ~CELL_WALL << 1;
                maze[ny][nx] &= ~CELL_WALL << 3;
                break;
            case SOUTH:
                maze[y][x] &= ~CELL_WALL << 2;
                maze[ny][nx] &= ~CELL_WALL;
                break;
            case WEST:
                maze[y][x] &= ~CELL_WALL << 3;
                maze[ny][nx] &= ~CELL_WALL << 1;
                break;
        }

        // Recursively generate the maze from the next cell
        generateMaze(nx, ny);
    }
}

// Print the maze to the console
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (maze[y][x]) {
                case CELL_EMPTY:
                    printf(" ");
                    break;
                case CELL_WALL:
                    printf("#");
                    break;
                case CELL_VISITED:
                    printf(".");
                    break;
            }
        }
        printf("\n");
    }
}

// Entry point
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the maze
    generateMaze(0, 0);

    // Print the maze to the console
    printMaze();

    return 0;
}