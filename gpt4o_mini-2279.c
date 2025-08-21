//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 21  // Width of the maze (should be an odd number)
#define HEIGHT 21 // Height of the maze (should be an odd number)

#define WALL '█'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point* points;
    int size;
    int capacity;
} List;

void initList(List* list) {
    list->size = 0;
    list->capacity = 10;
    list->points = malloc(sizeof(Point) * list->capacity);
}

void addToList(List* list, Point p) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->points = realloc(list->points, sizeof(Point) * list->capacity);
    }
    list->points[list->size++] = p;
}

int inList(List* list, Point p) {
    for (int i = 0; i < list->size; i++) {
        if (list->points[i].x == p.x && list->points[i].y == p.y) {
            return 1;
        }
    }
    return 0;
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    // Initialize the maze with walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }

    // Random starting point
    int startX = 1 + (rand() % ((WIDTH - 2) / 2)) * 2;
    int startY = 1 + (rand() % ((HEIGHT - 2) / 2)) * 2;

    maze[startY][startX] = PATH; // Start point

    List walls;
    initList(&walls);

    // Add initial walls
    Point initialPoint = {startX, startY};
    addToList(&walls, initialPoint);

    // Add neighboring walls to the list
    while (walls.size > 0) {
        // Get a random wall from the list
        int randomIndex = rand() % walls.size;
        Point wall = walls.points[randomIndex];

        // Check for neighboring path
        int numPaths = 0;
        Point paths[4];
        if (wall.x > 1 && maze[wall.y][wall.x - 2] == PATH) {
            paths[numPaths++] = (Point){wall.x - 2, wall.y};
        }
        if (wall.x < WIDTH - 2 && maze[wall.y][wall.x + 2] == PATH) {
            paths[numPaths++] = (Point){wall.x + 2, wall.y};
        }
        if (wall.y > 1 && maze[wall.y - 2][wall.x] == PATH) {
            paths[numPaths++] = (Point){wall.x, wall.y - 2};
        }
        if (wall.y < HEIGHT - 2 && maze[wall.y + 2][wall.x] == PATH) {
            paths[numPaths++] = (Point){wall.x, wall.y + 2};
        }

        // If exactly one neighboring path exists, carve the wall
        if (numPaths == 1) {
            maze[wall.y][wall.x] = PATH; // Carve the wall
            Point path = paths[0];
            maze[(wall.y + path.y) / 2][(wall.x + path.x) / 2] = PATH; // Carve the path

            // Add neighboring walls to the list
            Point newWalls[4] = {
                {wall.x - 1, wall.y}, {wall.x + 1, wall.y},
                {wall.x, wall.y - 1}, {wall.x, wall.y + 1}
            };
            for (int i = 0; i < 4; i++) {
                Point newWall = newWalls[i];
                if (newWall.x > 0 && newWall.x < WIDTH && newWall.y > 0 && newWall.y < HEIGHT) {
                    if (maze[newWall.y][newWall.x] == WALL && !inList(&walls, newWall)) {
                        addToList(&walls, newWall);
                    }
                }
            }
        }

        // Remove the processed wall
        walls.points[randomIndex] = walls.points[--walls.size];
    }

    // Free up the allocated memory for walls
    free(walls.points);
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
    srand(time(NULL)); // Seed for random number generation

    char maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);

    return 0;
}