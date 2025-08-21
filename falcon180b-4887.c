//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

void generateMaze(char maze[HEIGHT][WIDTH]);
void printMaze(const char maze[HEIGHT][WIDTH]);
int findExit(int x, int y, char maze[HEIGHT][WIDTH]);

int main() {
    srand(time(0));

    char maze[HEIGHT][WIDTH];
    generateMaze(maze);
    printMaze(maze);

    int startX = 0;
    int startY = 0;
    int endX = findExit(startX, startY, maze);

    printf("Start: (%d, %d)\n", startX, startY);
    printf("End: (%d, %d)\n", endX, startY);

    return 0;
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Set start and end points
    maze[0][0] = '.';
    maze[HEIGHT - 1][WIDTH - 1] = 'E';
}

void printMaze(const char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int findExit(int x, int y, char maze[HEIGHT][WIDTH]) {
    int dx = 0;
    int dy = -1;

    while (maze[y][x]!= 'E') {
        if (maze[y][x] == '#') {
            if (dx == 0 && maze[y - 1][x]!= '#') {
                dy = -1;
            } else if (dx == 0 && maze[y + 1][x]!= '#') {
                dy = 1;
            } else if (dy == -1 && maze[y][x - 1]!= '#') {
                dx = -1;
            } else if (dy == -1 && maze[y][x + 1]!= '#') {
                dx = 1;
            }
        } else {
            dx = 0;
            dy = -1;
        }

        x += dx;
        y += dy;
    }

    return x;
}