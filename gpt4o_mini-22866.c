//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

typedef struct {
    int x, y;
} Position;

void initializeMaze(int maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1; // Walls
        }
    }
}

void carvePath(int maze[HEIGHT][WIDTH], Position pos) {
    int directions[4][2] = {{-2, 0}, {2, 0}, {0, -2}, {0, 2}};
    for (int i = 0; i < 4; i++) {
        int dir = rand() % 4;
        int temp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[dir][0];
        directions[i][1] = directions[dir][1];
        directions[dir][0] = temp[0];
        directions[dir][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int newX = pos.x + directions[i][0];
        int newY = pos.y + directions[i][1];
        if (newX > 0 && newX < WIDTH && newY > 0 && newY < HEIGHT && maze[newY][newX] == 1) {
            maze[newY][newX] = 0; // Carve out this cell
            maze[pos.y + directions[i][1] / 2][pos.x + directions[i][0] / 2] = 0; // Carve the wall
            carvePath(maze, (Position){newX, newY});
        }
    }
}

void generateMaze(int maze[HEIGHT][WIDTH]) {
    srand(time(NULL));
    initializeMaze(maze);
    maze[1][1] = 0; // Starting point
    carvePath(maze, (Position){1, 1});
}

void printMaze(const int maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("█"); // Wall
            } else {
                printf(" "); // Path
            }
        }
        printf("\n");
    }
}

int main() {
    int maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);
    return 0;
}