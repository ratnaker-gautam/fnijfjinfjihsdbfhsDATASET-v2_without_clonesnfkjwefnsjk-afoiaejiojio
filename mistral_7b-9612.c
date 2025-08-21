//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <stdint.h>

#define WIDTH 21
#define HEIGHT 11
#define MARGIN 1

typedef struct {
    int x, y;
} Point;

void print_maze(int maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i < MARGIN || i > HEIGHT - MARGIN || j < MARGIN || j > WIDTH - MARGIN)
                printf("%c", j < WIDTH - 1 && (i == MARGIN || i == HEIGHT - MARGIN) ? '#' : ' ');
            else
                printf(maze[j][i] ? "  " : " %c", j + 'A');
        }
        printf("\n");
    }
}

void dfs(int maze[WIDTH][HEIGHT], int visited[WIDTH][HEIGHT], Point stack[WIDTH * HEIGHT], int top, int x, int y) {
    maze[x][y] = 1;
    visited[x][y] = 1;

    stack[top++] = (Point){x, y};

    while (top > 0) {
        Point current = stack[--top];
        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};

        for (int i = 0; i < 4; i++) {
            int nx = current.x + dx[i];
            int ny = current.y + dy[i];

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !visited[nx][ny] && maze[nx][ny]) {
                visited[nx][ny] = 1;
                maze[nx][ny] = 1;
                stack[top++] = (Point){nx, ny};
            }
        }
    }
}

void generate_maze(int maze[WIDTH][HEIGHT]) {
    int visited[WIDTH][HEIGHT] = {0};
    Point stack[WIDTH * HEIGHT] = {0};
    int top = 0;

    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i < MARGIN || i > HEIGHT - MARGIN || j < MARGIN || j > WIDTH - MARGIN)
                maze[j][i] = 0;
            else
                maze[j][i] = 1;
        }
    }

    dfs(maze, visited, stack, 0, rand() % (WIDTH - 2) + MARGIN, rand() % (HEIGHT - 2) + MARGIN);
}

int main() {
    int maze[WIDTH][HEIGHT] = {0};

    generate_maze(maze);
    print_maze(maze);

    return 0;
}