//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define WALL 0
#define PATH 1
#define EMPTY 2

int maze[MAX_SIZE][MAX_SIZE];
int visited[MAX_SIZE][MAX_SIZE];
int startX = 0;
int startY = 0;
int endX = 0;
int endY = 0;

void initializeMaze() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            maze[i][j] = EMPTY;
            visited[i][j] = 0;
        }
    }
    maze[startX][startY] = PATH;
    maze[endX][endY] = PATH;
    visited[startX][startY] = 1;
    visited[endX][endY] = 1;
}

void printMaze() {
    int i, j;
    printf("Maze:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValid(int x, int y) {
    if (x < 0 || y < 0 || x >= MAX_SIZE || y >= MAX_SIZE || maze[x][y] == WALL) {
        return 0;
    }
    return 1;
}

void bfs() {
    int queue[MAX_SIZE];
    int front = 0;
    int back = 0;
    int x, y;
    queue[back++] = startX;
    queue[back++] = startY;
    visited[startX][startY] = 1;
    while (front < back) {
        x = queue[front++];
        y = queue[front++];
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (isValid(x + i, y + j) && maze[x + i][y + j] == EMPTY && visited[x + i][y + j] == 0) {
                    maze[x + i][y + j] = PATH;
                    visited[x + i][y + j] = 1;
                    queue[back++] = x + i;
                    queue[back++] = y + j;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int i, j;
    int rows = rand() % 100;
    int cols = rand() % 100;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            maze[i][j] = (rand() % 3) + 1;
        }
    }
    initializeMaze();
    bfs();
    printMaze();
    return 0;
}