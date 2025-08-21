//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

int maze[WIDTH][HEIGHT];

void generateMaze(int x, int y, int visited[]) {
    visited[x * HEIGHT + y] = 1;

    maze[x][y] = 0;

    int dx[4] = {-1, 0, 1, 1};
    int dy[4] = {-1, 1, 1, 0};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[nx][ny] == 1 && visited[nx * HEIGHT + ny] == 0) {
            generateMaze(nx, ny, visited);
            maze[x][y] = 1; // backtrack
            maze[(x + nx) / 2][(y + ny) / 2] = 0; // connect two walls
        }
    }
}

void printMaze(int visited[]) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int x = i / HEIGHT;
        int y = i % HEIGHT;

        if (visited[i] == 0) {
            printf("#");
        } else {
            if (maze[x][y] == 1) {
                printf(" ");
            } else {
                printf(".");
            }
        }

        if ((i + 1) % HEIGHT == 0) {
            printf("\n");
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        maze[i / HEIGHT][i % HEIGHT] = 1;
    }

    int visited[WIDTH * HEIGHT];
    generateMaze(1, 1, visited);
    printMaze(visited);

    return 0;
}