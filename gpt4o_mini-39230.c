//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Point;

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int isValid(Point pt) {
    return (pt.x > 0 && pt.x < WIDTH - 1 && pt.y > 0 && pt.y < HEIGHT - 1);
}

void generateMaze(char maze[HEIGHT][WIDTH], Point start) {
    maze[start.y][start.x] = PATH;

    Point directions[4] = {
        {2, 0}, {-2, 0}, {0, 2}, {0, -2}
    };

    for (int i = 0; i < 4; i++) {
        // Shuffle directions to create random paths
        int j = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        Point dir = directions[i];
        Point next = {start.x + dir.x, start.y + dir.y};
        Point wall = {start.x + dir.x / 2, start.y + dir.y / 2};

        if (isValid(next) && maze[next.y][next.x] == WALL) {
            maze[wall.y][wall.x] = PATH; // Remove the wall
            generateMaze(maze, next);
        }
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    Point start = {1, 1};

    srand(time(NULL));
    initializeMaze(maze);
    generateMaze(maze, start);
    printMaze(maze);

    return 0;
}