//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21 // Maze width
#define HEIGHT 21 // Maze height

typedef enum { WALL, OPEN } Cell; // Defining cell types

typedef struct {
    Cell cells[HEIGHT][WIDTH];
    int visited[HEIGHT][WIDTH]; // Track visited cells for recursion
} Maze;

void initializeMaze(Maze *maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Mark as wall or open based on position
            if (x % 2 == 0 || y % 2 == 0) {
                maze->cells[y][x] = WALL;
            } else {
                maze->cells[y][x] = OPEN;                
            }
            maze->visited[y][x] = 0; // Not visited yet
        }
    }
}

void printMaze(Maze *maze) {
    printf("\nHere's the maze (your eyes must not wander!):\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze->cells[y][x] == WALL) {
                printf(" #");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int isSafe(Maze *maze, int x, int y) {
    return (y > 0 && y < HEIGHT && x > 0 && x < WIDTH && maze->cells[y][x] == OPEN);
}

void carvePath(Maze *maze, int x, int y) {
    // Directions array to determine movement
    int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0], tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    maze->visited[y][x] = 1; // Mark this cell as visited

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0] * 2;
        int ny = y + directions[i][1] * 2;

        if (isSafe(maze, nx, ny) && !maze->visited[ny][nx]) {
            maze->cells[y + directions[i][1]][x + directions[i][0]] = OPEN; // Carve passage
            carvePath(maze, nx, ny);
        }
    }
}

int main() {
    srand(time(0)); // Seed random number generator
    Maze maze;

    // Initialize the maze
    initializeMaze(&maze);
    // Start carving the path from a random position in the maze
    carvePath(&maze, 1, 1);
    // Print the perfectly paranoid maze
    printMaze(&maze);

    printf("\nAvoid the walls... they are watching!\n");
    return 0;
}