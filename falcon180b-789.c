//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Cell;

void generateMaze(Cell maze[20][20], int startX, int startY) {
    int width = 20;
    int height = 20;
    int count = 0;
    srand(time(NULL));

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            maze[i][j].x = i;
            maze[i][j].y = j;
        }
    }

    Cell start = {startX, startY};
    Cell current = start;

    while (count < 100) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        if (dx == 0 && dy == 0)
            continue;

        Cell next = {current.x + dx, current.y + dy};

        if (next.x >= 0 && next.x < height && next.y >= 0 && next.y < width) {
            if (maze[next.x][next.y].x == -1) {
                maze[current.x][current.y].x = next.x;
                maze[current.x][current.y].y = next.y;
                maze[next.x][next.y].x = current.x;
                maze[next.x][next.y].y = current.y;
                current = next;
                ++count;
            }
        }
    }
}

void printMaze(Cell maze[20][20]) {
    int width = 20;
    int height = 20;

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            if (maze[i][j].x!= -1 && maze[i][j].y!= -1) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    Cell maze[20][20];
    generateMaze(maze, 0, 0);
    printMaze(maze);

    return 0;
}