//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <unistd.h>
#include <string.h>
#define WIDTH 21
#define HEIGHT 21
#define START_X 1
#define START_Y 1
#define END_X WIDTH - 2
#define END_Y HEIGHT - 2

typedef struct {
    int x;
    int y;
} point;

bool maze[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];
point stack[WIDTH * HEIGHT];
int top;

void dfs(int x, int y) {
    visited[y][x] = true;
    maze[y][x] = false;

    point current = {x, y};
    stack[top++] = current;

    int dx[4] = {1, 1, -1, -1};
    int dy[4] = {1, -1, 1, -1};

    for (int i = 0; i < 4; i++) {
        int nx = current.x + dx[i];
        int ny = current.y + dy[i];

        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !visited[ny][nx] && maze[ny][nx]) {
            dfs(nx, ny);
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == START_Y && j == START_X) {
                printf("S");
            } else if (i == END_Y && j == END_X) {
                printf("E");
            } else if (maze[i][j]) {
                printf(".");
            } else if (visited[i][j]) {
                printf("V");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    memset(maze, true, sizeof(maze));

    // Set the starting and ending points of the maze
    maze[START_Y][START_X] = false;

    dfs(START_X, START_Y);

    // Print the maze
    print_maze();

    return 0;
}