//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 20

typedef struct {
    int x, y;
} Cell;

Cell maze[SIZE][SIZE];
int startX, startY, endX, endY;

void generateMaze(int x, int y) {
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int dir = rand() % 4;
    maze[x][y].x = x;
    maze[x][y].y = y;
    int count = 0;
    while (count < 4) {
        int nx = x + directions[dir][0];
        int ny = y + directions[dir][1];
        if (nx >= 0 && nx < SIZE && ny >= 0 && ny < SIZE && maze[nx][ny].x == -1) {
            maze[nx][ny].x = x;
            maze[nx][ny].y = y;
            count++;
        }
        dir = (dir + 1) % 4;
    }
}

void printMaze() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (maze[i][j].x!= -1) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            maze[i][j].x = -1;
        }
    }
    generateMaze(0, 0);
    printMaze();
    maze[startX][startY].x = 1;
    maze[endX][endY].x = 2;
    return 0;
}