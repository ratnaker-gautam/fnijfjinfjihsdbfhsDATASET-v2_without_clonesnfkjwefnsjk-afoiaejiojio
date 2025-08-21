//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: distributed
// Maze.h

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_DEPTH 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    int size;
    int visited[WIDTH][HEIGHT];
    int depth;
    int maze[WIDTH][HEIGHT];
} Maze;

void initMaze(Maze *maze) {
    maze->size = WIDTH * HEIGHT;
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze->visited[i][j] = 0;
            maze->maze[i][j] = 0;
        }
    }
    maze->depth = 0;
}

void generateMaze(Maze *maze, int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    if (maze->visited[x][y]) return;

    maze->visited[x][y] = 1;
    maze->maze[x][y] = 1;

    int directions[4] = {0, 1, 2, 3};
    int num_directions = 4;
    while (num_directions > 0) {
        int dir = directions[rand() % num_directions];
        int new_x = x + (dir == 0 ? -1 : (dir == 1 ? 1 : 0));
        int new_y = y + (dir == 2 ? -1 : (dir == 3 ? 1 : 0));
        generateMaze(maze, new_x, new_y);
        num_directions--;
    }
}

void printMaze(Maze *maze) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze->maze[i][j]) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Maze maze;
    initMaze(&maze);
    generateMaze(&maze, rand() % WIDTH, rand() % HEIGHT);
    printMaze(&maze);
    return 0;
}