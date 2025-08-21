//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

void generateMaze(char maze[10][10], int startX, int startY) {
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int randDir;
    int x = startX, y = startY;

    maze[y][x] = 'S';
    while (1) {
        randDir = rand() % 4;
        int newX = x + directions[randDir][0];
        int newY = y + directions[randDir][1];

        if (newX >= 0 && newX < 10 && newY >= 0 && newY < 10 && maze[newY][newX] == '#') {
            maze[y][x] = '#';
            x = newX;
            y = newY;
        } else {
            maze[y][x] = '.';
            break;
        }
    }
}

int main() {
    srand(time(0));

    char maze[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            maze[i][j] = '#';
        }
    }

    int startX, startY;
    do {
        startX = rand() % 10;
        startY = rand() % 10;
    } while (maze[startY][startX]!= '#');

    generateMaze(maze, startX, startY);

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}