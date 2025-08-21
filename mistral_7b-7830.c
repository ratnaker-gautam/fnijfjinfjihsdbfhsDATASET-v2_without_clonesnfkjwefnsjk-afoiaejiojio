//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define CHAR_LIMIT 256

typedef struct {
    int x, y;
} position;

typedef char cell;

void generate_maze(cell maze[WIDTH][HEIGHT]) {
    position stack[WIDTH * HEIGHT / 2];
    int top = 0;
    position current = {0, 0};
    int visited[WIDTH][HEIGHT] = {0};

    maze[current.x][current.y] = ' ';
    visited[current.x][current.y] = 1;
    stack[top++] = current;

    while (top > 0) {
        current = stack[--top];

        int dx[4] = {-1, 0, 1, 0};
        int dy[4] = {0, 1, 0, -1};

        for (int i = 0; i < 4; i++) {
            int nx = current.x + dx[i];
            int ny = current.y + dy[i];

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !visited[nx][ny]) {
                maze[nx][ny] = ' ';
                visited[nx][ny] = 1;
                stack[top++] = (position){nx, ny};
            }
        }
    }
}

void print_maze(cell maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[j][i]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    cell maze[WIDTH][HEIGHT];

    generate_maze(maze);
    print_maze(maze);

    return 0;
}