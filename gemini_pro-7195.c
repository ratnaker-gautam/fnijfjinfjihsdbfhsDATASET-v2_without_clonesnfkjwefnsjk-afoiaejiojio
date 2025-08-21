//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int steps;

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int canMove(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && !visited[y][x] && maze[y][x] != '#';
}

int move(int x, int y) {
    visited[y][x] = 1;
    steps++;

    if (x == WIDTH - 1 && y == HEIGHT - 1) {
        return 1;
    }

    int dx[] = {0, 1, 0, -1};
    int dy[] = {1, 0, -1, 0};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (canMove(nx, ny)) {
            if (move(nx, ny)) {
                return 1;
            }
        }
    }

    return 0;
}

void generateMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#';
        }
    }

    int x = 0;
    int y = 0;

    while (1) {
        int dx[] = {0, 1, 0, -1};
        int dy[] = {1, 0, -1, 0};

        int i = rand() % 4;

        int nx = x + dx[i];
        int ny = y + dy[i];

        if (canMove(nx, ny)) {
            maze[y][x] = ' ';
            maze[ny][nx] = ' ';
            x = nx;
            y = ny;
        }

        if (x == WIDTH - 1 && y == HEIGHT - 1) {
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    generateMaze();
    printMaze();

    int x = 0;
    int y = 0;

    if (move(x, y)) {
        printf("Solved in %d steps\n", steps);
    } else {
        printf("No solution\n");
    }

    return 0;
}