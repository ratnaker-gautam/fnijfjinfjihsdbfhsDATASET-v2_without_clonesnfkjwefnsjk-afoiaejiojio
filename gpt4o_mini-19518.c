//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

enum Cell { PATH = 0, WALL, VISITED };

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    enum Cell grid[WIDTH][HEIGHT];
    Point start;
    Point end;
} Maze;

void initializeMaze(Maze* maze) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze->grid[i][j] = WALL; // Initialize all cells as walls
        }
    }

    // Randomly set the start and end points
    maze->start.x = rand() % WIDTH;
    maze->start.y = rand() % HEIGHT;
    maze->end.x = rand() % WIDTH;
    maze->end.y = rand() % HEIGHT;

    // Ensure the start and end points are paths
    maze->grid[maze->start.x][maze->start.y] = PATH;
    maze->grid[maze->end.x][maze->end.y] = PATH;
}

void carvePath(Maze* maze, int x, int y) {
    int directions[4][2] = { { 0, 2 }, { 2, 0 }, { 0, -2 }, { -2, 0 } };
    // Shuffle the directions to create randomness
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0], tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];
        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && maze->grid[newX][newY] == WALL) {
            maze->grid[newX][newY] = PATH;
            maze->grid[x + directions[i][0] / 2][y + directions[i][1] / 2] = PATH; // Carve path
            carvePath(maze, newX, newY); // Recursive call to carve more paths
        }
    }
}

void generateMaze(Maze* maze) {
    carvePath(maze, maze->start.x, maze->start.y);
}

void printMaze(const Maze* maze) {
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            if (maze->grid[i][j] == WALL) {
                printf("█");
            } else if (maze->grid[i][j] == PATH) {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Start: (%d, %d) End: (%d, %d)\n", maze->start.x, maze->start.y, maze->end.x, maze->end.y);
}

int main() {
    srand(time(NULL));

    Maze maze;
    initializeMaze(&maze);
    generateMaze(&maze);
    printMaze(&maze);

    return 0;
}