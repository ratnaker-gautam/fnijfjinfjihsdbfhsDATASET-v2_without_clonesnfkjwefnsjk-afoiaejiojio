//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define SPACE ' '

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL; // Set walls
            } else {
                maze[y][x] = SPACE; // Set spaces
            }
        }
    }
}

void createMaze(int x, int y) {
    int direction[4][2] = {{0, 2}, {2, 0}, {0, -2}, {-2, 0}};
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = direction[i][0];
        int tempY = direction[i][1];
        direction[i][0] = direction[j][0];
        direction[i][1] = direction[j][1];
        direction[j][0] = tempX;
        direction[j][1] = tempY;
    }

    for (int d = 0; d < 4; d++) {
        int newX = x + direction[d][0];
        int newY = y + direction[d][1];

        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == SPACE) {
            maze[y + direction[d][1] / 2][x + direction[d][0] / 2] = SPACE; // Remove wall
            createMaze(newX, newY);
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

void addStartEnd() {
    maze[1][0] = SPACE; // Start point
    maze[HEIGHT - 2][WIDTH - 1] = SPACE; // End point
}

bool solveMaze(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || maze[y][x] == WALL) {
        return false; // Out of bounds or hit a wall
    }
    if (maze[y][x] == SPACE) {
        maze[y][x] = '.'; // Mark the path
        if ((x == WIDTH - 1 && y == HEIGHT - 2) || solveMaze(x + 1, y) || solveMaze(x, y + 1) || solveMaze(x - 1, y) || solveMaze(x, y - 1)) {
            return true; // Found the exit
        }
        maze[y][x] = SPACE; // Unmark the path (backtrack)
    }
    return false;
}

int main() {
    srand(time(NULL));
    initializeMaze();
    createMaze(1, 1);
    addStartEnd();
    
    printf("Generated Maze:\n");
    printMaze();
    
    if (solveMaze(0, 1)) {
        printf("\nSolved Maze Path:\n");
        printMaze();
    } else {
        printf("No solution found!\n");
    }

    return 0;
}