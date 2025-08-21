//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position* cells;
    int size;
    int capacity;
} CellList;

void initCellList(CellList* list, int capacity) {
    list->cells = (Position*)malloc(capacity * sizeof(Position));
    list->size = 0;
    list->capacity = capacity;
}

void addCell(CellList* list, int x, int y) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->cells = (Position*)realloc(list->cells, list->capacity * sizeof(Position));
    }
    list->cells[list->size].x = x;
    list->cells[list->size].y = y;
    list->size++;
}

void freeCellList(CellList* list) {
    free(list->cells);
}

int isInBounds(int x, int y) {
    return x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1;
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    // Initialize the maze with walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }

    // Randomly starting point
    int startX = rand() % (WIDTH / 2) * 2 + 1;
    int startY = rand() % (HEIGHT / 2) * 2 + 1;
    maze[startY][startX] = PATH;

    // Cell List for walls to be added to maze
    CellList wallList;
    initCellList(&wallList, 100);
    addCell(&wallList, startX, startY);

    while (wallList.size > 0) {
        // Choose a random wall
        int randIndex = rand() % wallList.size;
        Position wall = wallList.cells[randIndex];

        // Check if the wall can be turned into a path
        int pathCount = 0;
        int wallX = wall.x;
        int wallY = wall.y;

        int directions[4][2] = {
            {0, -2},   // Up
            {2, 0},    // Right
            {0, 2},    // Down
            {-2, 0}    // Left
        };

        for (int i = 0; i < 4; i++) {
            int newX = wallX + directions[i][0];
            int newY = wallY + directions[i][1];

            if (isInBounds(newX, newY) && maze[newY][newX] == PATH) {
                pathCount++;
            }
        }

        if (pathCount == 1) {
            maze[wallY][wallX] = PATH;
            // Add adjacent walls to the list
            for (int i = 0; i < 4; i++) {
                int newWallX = wallX + directions[i][0];
                int newWallY = wallY + directions[i][1];

                if (isInBounds(newWallX, newWallY) && maze[newWallY][newWallX] == WALL) {
                    addCell(&wallList, newWallX, newWallY);
                }
            }
        }

        // Remove this wall from the list
        wallList.cells[randIndex] = wallList.cells[--wallList.size];
    }

    freeCellList(&wallList);
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    char maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);

    return 0;
}