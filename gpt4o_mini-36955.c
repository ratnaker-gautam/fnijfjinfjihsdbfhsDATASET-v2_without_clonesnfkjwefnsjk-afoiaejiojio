//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    int maze[HEIGHT][WIDTH];
    Point start;
    Point end;
} Maze;

void initMaze(Maze *maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze->maze[y][x] = 1; // Initialize all walls
        }
    }
}

void printMaze(Maze *maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == maze->start.x && y == maze->start.y) {
                printf("S "); // Start point
            } else if (x == maze->end.x && y == maze->end.y) {
                printf("E "); // End point
            } else {
                printf("%d ", maze->maze[y][x]);
            }
        }
        printf("\n");
    }
}

int isValidMove(int x, int y) {
    return (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT);
}

void carvePath(Maze *maze, int x, int y) {
    int directions[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };
    int randomDirIndex;
    
    maze->maze[y][x] = 0; // Carve out path
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % (i + 1);
        int tmp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tmp[0];
        directions[j][1] = tmp[1];
    }

    for (int i = 0; i < 4; i++) {
        int nextX = x + directions[i][0] * 2;
        int nextY = y + directions[i][1] * 2;
        
        if (isValidMove(nextX, nextY) && maze->maze[nextY][nextX] == 1) {
            maze->maze[y + directions[i][1]][x + directions[i][0]] = 0; // Remove wall
            carvePath(maze, nextX, nextY); // Recursively carve path
        }
    }
}

void generateMaze(Maze *maze) {
    srand(time(0)); // Seed for random generation
    maze->start.x = 1; maze->start.y = 1; // Start point
    maze->end.x = WIDTH - 2; maze->end.y = HEIGHT - 2; // End point
    carvePath(maze, maze->start.x, maze->start.y);
}

int main() {
    Maze maze;
    initMaze(&maze);
    generateMaze(&maze);
    printMaze(&maze);
    return 0;
}