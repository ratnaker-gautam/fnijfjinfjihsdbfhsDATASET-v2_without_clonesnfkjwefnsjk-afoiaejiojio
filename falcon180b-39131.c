//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

void printMaze(int maze[100][100], int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int width, height;
    printf("Enter the width and height of the maze: ");
    scanf("%d %d", &width, &height);
    int maze[100][100];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            maze[i][j] = 1;
        }
    }
    Point start = {0, rand() % height};
    Point end = {width - 1, rand() % height};
    int x = start.x;
    int y = start.y;
    maze[y][x] = 0;
    while (x!= end.x || y!= end.y) {
        int dir = rand() % 4;
        switch (dir) {
            case 0:
                if (x > 0 && maze[y][x - 1] == 1) {
                    maze[y][x] = 0;
                    maze[y][x - 1] = 0;
                    x--;
                }
                break;
            case 1:
                if (y > 0 && maze[y - 1][x] == 1) {
                    maze[y][x] = 0;
                    maze[y - 1][x] = 0;
                    y--;
                }
                break;
            case 2:
                if (x < width - 1 && maze[y][x + 1] == 1) {
                    maze[y][x] = 0;
                    maze[y][x + 1] = 0;
                    x++;
                }
                break;
            case 3:
                if (y < height - 1 && maze[y + 1][x] == 1) {
                    maze[y][x] = 0;
                    maze[y + 1][x] = 0;
                    y++;
                }
                break;
        }
    }
    printMaze(maze, width, height);
    return 0;
}