//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define WALL 'X'
#define PATH ' '
#define START 'S'
#define END 'E'

// Maze structure
typedef struct {
    char grid[HEIGHT][WIDTH];
    int startX, startY;
    int endX, endY;
} Maze;

void initializeMaze(Maze *maze) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze->grid[i][j] = WALL;
        }
    }
    maze->startX = 1;
    maze->startY = 0;
    maze->endX = WIDTH - 2;
    maze->endY = HEIGHT - 1;
    maze->grid[maze->startY][maze->startX] = START;
    maze->grid[maze->endY][maze->endX] = END;
}

void printMaze(Maze *maze) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze->grid[i][j]);
        }
        putchar('\n');
    }
}

bool isValidMove(int x, int y, Maze *maze) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze->grid[y][x] != WALL);
}

void generateMaze(Maze *maze, int x, int y) {
    // Random directions: Right, Down, Left, Up
    int directions[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };
    
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0] * 2;
        int newY = y + directions[i][1] * 2;
        
        if (isValidMove(newX, newY, maze)) {
            maze->grid[newY][newX] = PATH; // Carve out the path
            maze->grid[y + directions[i][1]][x + directions[i][0]] = PATH; // Carve path between cells
            
            generateMaze(maze, newX, newY);
        }
    }
}

void createMaze(Maze *maze) {
    generateMaze(maze, maze->startX, maze->startY + 1);
}

int main() {
    srand(time(NULL));

    Maze maze;
    initializeMaze(&maze);
    createMaze(&maze);
    printMaze(&maze);

    return 0;
}