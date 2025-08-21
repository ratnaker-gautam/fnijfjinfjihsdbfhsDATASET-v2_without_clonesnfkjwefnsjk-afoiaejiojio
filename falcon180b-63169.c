//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH''
#define START 'S'
#define END 'E'

void generateMaze(char maze[HEIGHT][WIDTH]);
void printMaze(const char maze[HEIGHT][WIDTH]);
int isValid(int x, int y);

int main() {
    srand(time(NULL));

    char maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);

    return 0;
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j] = WALL;
        }
    }

    int startX = rand() % HEIGHT;
    int startY = rand() % WIDTH;
    maze[startX][startY] = START;

    int endX = rand() % HEIGHT;
    int endY = rand() % WIDTH;
    maze[endX][endY] = END;

    int x = startX;
    int y = startY;
    while (1) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        if (dx == 0 && dy == 0)
            continue;

        int nx = x + dx;
        int ny = y + dy;

        if (isValid(nx, ny) && maze[nx][ny] == WALL) {
            maze[x][y] |= (1 << (dx + 2 * dy));
            x = nx;
            y = ny;
        } else {
            break;
        }
    }
}

void printMaze(const char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}