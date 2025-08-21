//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} point;

char maze[HEIGHT][WIDTH];
point stack[HEIGHT * WIDTH / 2];
int top = -1;

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

bool is_valid(int x, int y) {
    return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH && maze[x][y] != '#';
}

void push(point p) {
    stack[++top] = p;
}

point pop() {
    return stack[top--];
}

void dfs(int start_x, int start_y) {
    point current = {start_x, start_y};
    maze[start_x][start_y] = '.' ;

    int dx[4] = {1, -1, -1, 1};
    int dy[4] = {-1, -1, 1, 1};

    for (int i = 0; i < 4; i++) {
        int next_x = current.x + dx[i];
        int next_y = current.y + dy[i];

        if (is_valid(next_x, next_y)) {
            point next = {next_x, next_y};
            push(current);
            dfs(next_x, next_y);
        }
    }
}

int main() {
    memset(maze, '#', sizeof(maze));

    // Fill maze with 'S' as starting point and 'E' as ending point
    maze[1][1] = 'S';
    maze[WIDTH - 2][HEIGHT - 2] = 'E';

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == '.') {
                point p = {i, j};
                push(p);
                dfs(i, j);
            }
        }
    }

    print_maze();

    while (!top < 0) {
        point current = pop();
        maze[current.x][current.y] = '.' ;
        printf("(%d, %d) ", current.x, current.y);
    }

    printf("\nPath found: %s\n", maze[1] + 1);

    return 0;
}