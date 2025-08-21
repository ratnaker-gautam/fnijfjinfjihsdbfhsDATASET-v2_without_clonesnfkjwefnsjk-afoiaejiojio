//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

bool maze[HEIGHT][WIDTH];
Point start = {1, 1}, end = {HEIGHT - 2, WIDTH - 2};
Point stack[HEIGHT * WIDTH / 2];
int top = 0;

bool isValidMove(int x, int y) {
    if (x < 0 || y < 0 || x >= HEIGHT || y >= WIDTH) return false;
    if (maze[x][y] || x == end.x && y == end.y) return false;
    return true;
}

void dfs(int x, int y) {
    maze[x][y] = true;
    stack[top++] = (Point) {x, y};

    if (x == end.x && y == end.y) {
        printf("Found path from (%d, %d) to (%d, %d)\n", start.x, start.y, end.x, end.y);
        while (top--) printf("%c%c", stack[top].x + 'A' - 1, stack[top].y + 'A' - 1);
        printf("\n");
        exit(0);
    }

    int dx[4] = {-1, 0, 1, 0};
    int dy[4] = {0, 1, 0, -1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];
        if (isValidMove(nx, ny)) {
            dfs(nx, ny);
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = (rand() % 2);
            if (i == start.x && j == start.y) maze[i][j] = false;
        }
    }

    printf("Maze:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            printf(maze[i][j] ? "#" : ".");
        printf("\n");
    }

    dfs(start.x, start.y);

    return 0;
}