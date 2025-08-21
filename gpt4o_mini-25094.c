//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Point;

char maze[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
            visited[y][x] = false;
        }
    }

    // Set starting point
    maze[1][1] = PATH;
    visited[1][1] = true;
}

bool isInBounds(int x, int y) {
    return x > 0 && x < WIDTH && y > 0 && y < HEIGHT;
}

bool canCarve(int x, int y) {
    int walls = 0;
    if (isInBounds(x, y - 2) && maze[y - 2][x] == WALL) walls++;
    if (isInBounds(x, y + 2) && maze[y + 2][x] == WALL) walls++;
    if (isInBounds(x - 2, y) && maze[y][x - 2] == WALL) walls++;
    if (isInBounds(x + 2, y) && maze[y][x + 2] == WALL) walls++;
    return walls >= 1;
}

void carvePassage(int x, int y) {
    visited[y][x] = true;
    maze[y][x] = PATH;

    // Random directions
    Point directions[4] = {{0, -2}, {2, 0}, {0, 2}, {-2, 0}};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        Point dir = directions[i];
        int newX = x + dir.x;
        int newY = y + dir.y;

        if (isInBounds(newX, newY) && !visited[newY][newX] && canCarve(newX, newY)) {
            // Carve wall
            maze[y + dir.y / 2][x + dir.x / 2] = PATH;
            carvePassage(newX, newY);
        }
    }
}

void generateMaze() {
    carvePassage(1, 1);
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    initializeMaze();
    generateMaze();
    printMaze();
    return 0;
}