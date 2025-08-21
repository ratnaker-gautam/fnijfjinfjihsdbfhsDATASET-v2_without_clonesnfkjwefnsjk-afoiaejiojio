//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int width;
    int height;
    char maze[100][100];
} Maze;

void generate_maze(Maze* maze, int x, int y, int width, int height);

int main() {
    Maze maze;
    srand(time(NULL));

    maze.width = 10;
    maze.height = 10;
    maze.maze[0][0] = '#';
    for (int i = 1; i < maze.width; i++) {
        maze.maze[0][i] = '.';
    }
    for (int i = 1; i < maze.height; i++) {
        maze.maze[i][0] = '.';
        maze.maze[i][maze.width-1] = '.';
    }

    for (int i = 1; i < maze.width-1; i++) {
        for (int j = 1; j < maze.height-1; j++) {
            generate_maze(&maze, i, j, maze.width, maze.height);
        }
    }

    for (int i = 0; i < maze.height; i++) {
        for (int j = 0; j < maze.width; j++) {
            printf("%c", maze.maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}

void generate_maze(Maze* maze, int x, int y, int width, int height) {
    int nx = x;
    int ny = y;

    maze->maze[y][x] = '#';

    if (x == 0) {
        while (ny < height && maze->maze[ny][nx]!= '#') {
            maze->maze[ny][nx] = '.';
            ny++;
        }
    } else if (x == width-1) {
        while (ny < height && maze->maze[ny][nx]!= '#') {
            maze->maze[ny][nx] = '.';
            ny++;
        }
    } else if (y == 0) {
        while (nx < width && maze->maze[ny][nx]!= '#') {
            maze->maze[ny][nx] = '.';
            nx++;
        }
    } else if (y == height-1) {
        while (nx < width && maze->maze[ny][nx]!= '#') {
            maze->maze[ny][nx] = '.';
            nx++;
        }
    } else {
        maze->maze[ny][nx] = '#';

        generate_maze(maze, nx-1, ny, width, height);
        generate_maze(maze, nx+1, ny, width, height);
        generate_maze(maze, nx, ny-1, width, height);
        generate_maze(maze, nx, ny+1, width, height);
    }
}