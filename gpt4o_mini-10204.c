//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point entry;
    Point exit;
    char maze[HEIGHT][WIDTH];
} Maze;

void initializeMaze(Maze* maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                maze->maze[y][x] = WALL;
            } else {
                maze->maze[y][x] = PATH;
            }
        }
    }
}

void carvePath(Maze* maze, int x, int y) {
    int dir[4] = {0, 1, 2, 3}; // Directions: up, right, down, left
    for (int i = 0; i < 4; i++) {
        int r = rand() % (4 - i); // Randomly select a direction
        int temp = dir[r];
        dir[r] = dir[i];
        dir[i] = temp; // Shuffle directions

        int dx = (temp == 1) - (temp == 3); // x increment
        int dy = (temp == 0) - (temp == 2); // y increment

        // Check if can carve
        if (maze->maze[y + dy * 2][x + dx * 2] == PATH) {
            maze->maze[y + dy][x + dx] = WALL; // Carve a wall
            maze->maze[y + dy * 2][x + dx * 2] = WALL; // Carve a path ahead
            carvePath(maze, x + dx * 2, y + dy * 2); // Carve recursively
        }
    }
}

void generateMaze(Maze* maze) {
    initializeMaze(maze);
    srand(time(NULL));
    int startX = 1 + (rand() % ((WIDTH - 2) / 2)) * 2; // Ensure odd starting x
    int startY = 1 + (rand() % ((HEIGHT - 2) / 2)) * 2; // Ensure odd starting y
    carvePath(maze, startX, startY);
    
    maze->entry.x = startX;
    maze->entry.y = startY;
    
    // Find exit point
    do {
        maze->exit.x = 1 + (rand() % ((WIDTH - 2) / 2)) * 2; // Odd x
        maze->exit.y = 1 + (rand() % ((HEIGHT - 2) / 2)) * 2; // Odd y
    } while (maze->maze[maze->exit.y][maze->exit.x] != PATH);
    
    maze->maze[maze->exit.y][maze->exit.x] = PATH; // Make sure exit is a path
}

void printMaze(Maze* maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == maze->entry.x && y == maze->entry.y)
                printf("E"); // Entry point
            else if (x == maze->exit.x && y == maze->exit.y)
                printf("X"); // Exit point
            else
                printf("%c", maze->maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    Maze myMaze;
    generateMaze(&myMaze);
    printMaze(&myMaze);
    return 0;
}