//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define HEIGHT 20
#define WIDTH 30

#define WALL '#'
#define PATH '.'
#define START 'S'
#define END 'E'
#define VISITED 'V'

char maze[HEIGHT][WIDTH];

void generateMaze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL;
        }
    }
    maze[0][0] = START;
    maze[HEIGHT - 1][WIDTH - 1] = END;
}

void printMaze() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int isValid(int x, int y) {
    return (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH);
}

void markPath(int x, int y) {
    maze[x][y] = PATH;
}

int main() {
    generateMaze();
    printMaze();

    int startX = 0, startY = 0;
    int endX = HEIGHT - 1, endY = WIDTH - 1;

    int q[HEIGHT][WIDTH];
    int front = 0, rear = -1;

    q[++rear][0] = startX;
    q[rear][1] = startY;

    while (front <= rear) {
        int x = q[front][0];
        int y = q[front][1];

        if (x == endX && y == endY) {
            printf("\nPath found!\n");
            break;
        }

        int dx[] = {0, 1, 0, -1};
        int dy[] = {-1, 0, 1, 0};

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (isValid(nx, ny) && maze[nx][ny] == PATH) {
                q[++rear][0] = nx;
                q[rear][1] = ny;
                markPath(nx, ny);
                break;
            }
        }

        if (++front == rear) {
            printf("\nNo path found.\n");
            break;
        }
    }

    return 0;
}