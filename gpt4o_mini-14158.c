//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define WALL '#'
#define PATH '.'
#define START 'S'
#define END 'E'

void initializeMaze(char maze[HEIGHT][WIDTH]);
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y);
void printMaze(char maze[HEIGHT][WIDTH]);
int isValidMove(char maze[HEIGHT][WIDTH], int x, int y);
void carvePath(char maze[HEIGHT][WIDTH], int x, int y);
void placeStartAndEnd(char maze[HEIGHT][WIDTH]);

int main() {
    char maze[HEIGHT][WIDTH];

    srand(time(NULL));

    initializeMaze(maze);
    generateMaze(maze, 1, 1);
    placeStartAndEnd(maze);
    printMaze(maze);

    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
        }
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    // Directions for moving in the maze: up, down, left, right
    int directions[4][2] = { { -2, 0 }, { 2, 0 }, { 0, -2 }, { 0, 2 } };
    int randomDirection;

    // Shuffle directions to ensure random pathways
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        randomDirection = rand() % 4;

        int nx = x + directions[randomDirection][0];
        int ny = y + directions[randomDirection][1];

        if (isValidMove(maze, nx, ny)) {
            carvePath(maze, x, y);
            generateMaze(maze, nx, ny);
        }
    }
}

int isValidMove(char maze[HEIGHT][WIDTH], int x, int y) {
    return (x > 0 && x < WIDTH && y > 0 && y < HEIGHT && maze[y][x] == PATH);
}

void carvePath(char maze[HEIGHT][WIDTH], int x, int y) {
    int dx = 0, dy = 0;

    // Carve a path to the next cell
    if (x % 2 == 0) {
        dy = (y + x) % 2 == 0 ? -2 : 2; // move either up or down
    } else {
        dx = (y + x) % 2 == 0 ? -2 : 2; // move either left or right
    }

    maze[y][x] = PATH; // Mark the current cell as a path
    maze[y + dy / 2][x + dx / 2] = PATH; // Carve between cells
}

void placeStartAndEnd(char maze[HEIGHT][WIDTH]) {
    maze[1][1] = START; // Set the start point
    maze[HEIGHT - 2][WIDTH - 2] = END; // Set the end point
}

void printMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}