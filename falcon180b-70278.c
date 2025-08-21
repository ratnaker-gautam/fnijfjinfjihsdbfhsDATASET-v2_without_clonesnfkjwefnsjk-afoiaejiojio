//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define HEIGHT 10
#define WIDTH 20

typedef struct {
    int x;
    int y;
} Point;

Point start, end;
int maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int path[HEIGHT][WIDTH];

void generate_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    start.x = rand() % HEIGHT;
    start.y = rand() % WIDTH;
    end.x = rand() % HEIGHT;
    end.y = rand() % WIDTH;
    maze[start.x][start.y] = 1;
    maze[end.x][end.y] = 2;
}

void visit(int x, int y) {
    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH &&!visited[x][y]) {
        visited[x][y] = 1;
        if (maze[x][y] == 1) {
            path[x][y] = 1;
        } else if (maze[x][y] == 2) {
            path[x][y] = 2;
        } else {
            path[x][y] = 0;
        }
        visit(x - 1, y);
        visit(x + 1, y);
        visit(x, y - 1);
        visit(x, y + 1);
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("X");
            } else if (maze[i][j] == 2) {
                printf("E");
            } else {
                printf("%d", path[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    visit(start.x, start.y);
    print_maze();
    return 0;
}