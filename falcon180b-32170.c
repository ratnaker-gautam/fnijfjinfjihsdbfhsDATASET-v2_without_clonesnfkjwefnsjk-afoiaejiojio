//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

void generateMaze(char maze[100][100], int startX, int startY) {
    int width = 100;
    int height = 100;
    int numWalls = 0;

    srand(time(NULL));

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    maze[startY][startX] = '.';

    while (numWalls < 10000) {
        int x = rand() % height;
        int y = rand() % width;

        if (maze[x][y] == '#' && (x > 0 && maze[x - 1][y] == '.' ||
                                    x < height - 1 && maze[x + 1][y] == '.' ||
                                    y > 0 && maze[x][y - 1] == '.' ||
                                    y < width - 1 && maze[x][y + 1] == '.')) {

            int count = 0;

            if (maze[x - 1][y] == '.')
                count++;

            if (maze[x + 1][y] == '.')
                count++;

            if (maze[x][y - 1] == '.')
                count++;

            if (maze[x][y + 1] == '.')
                count++;

            if (count == 1) {
                maze[x][y] = '.';
                numWalls++;
            }
        }
    }
}

void printMaze(char maze[100][100]) {
    int width = 100;
    int height = 100;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char maze[100][100];
    generateMaze(maze, 0, 0);
    printMaze(maze);

    return 0;
}