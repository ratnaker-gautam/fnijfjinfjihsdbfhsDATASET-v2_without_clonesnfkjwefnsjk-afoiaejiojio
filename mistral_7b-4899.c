//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 15
#define MAX_DEPTH 10

typedef struct Cell {
    int x, y;
    int isWall;
    int isVisited;
} Cell;

void generateMaze(Cell maze[WIDTH][HEIGHT], int x, int y, int depth) {
    maze[x][y].isVisited = 1;

    if (depth > MAX_DEPTH || (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)) {
        maze[x][y].isWall = 1;
        return;
    }

    maze[x][y].isWall = 0;

    int dx[4] = {1, 1, -1, -1};
    int dy[4] = {1, -1, 1, -1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        if (maze[nx][ny].isVisited) continue;

        generateMaze(maze, nx, ny, depth + 1);

        maze[x][y].isWall = 1;

        if (maze[nx][ny].x % 2 == 0 && maze[nx][ny].y % 2 == 0) {
            maze[x][y].isWall = 0;
        }
    }
}

void printMaze(Cell maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j].isWall) printf("#");
            else printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Cell maze[WIDTH][HEIGHT];

    for (int i = 0; i < WIDTH; i++)
        for (int j = 0; j < HEIGHT; j++)
            maze[i][j].isVisited = 0;

    generateMaze(maze, WIDTH / 2, HEIGHT / 2, 0);
    printMaze(maze);

    return 0;
}