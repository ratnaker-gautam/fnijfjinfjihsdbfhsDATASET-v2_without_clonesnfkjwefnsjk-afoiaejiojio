//MISTRAL-7B DATASET v1.0 Category: Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 25
#define HEIGHT 25
#define WALL 0
#define PATH 1
#define VISITED 2

typedef struct {
    int x, y;
} Point;

void dfs(int x, int y, int **maze) {
    maze[x][y] = VISITED;
    Point neighbors[4];
    int count = 0;

    if (x > 0 && maze[x - 1][y] == WALL) {
        neighbors[count++] = (Point) {x - 1, y};
    }

    if (x < HEIGHT - 1 && maze[x + 1][y] == WALL) {
        neighbors[count++] = (Point) {x + 1, y};
    }

    if (y > 0 && maze[x][y - 1] == WALL) {
        neighbors[count++] = (Point) {x, y - 1};
    }

    if (y < WIDTH - 1 && maze[x][y + 1] == WALL) {
        neighbors[count++] = (Point) {x, y + 1};
    }

    for (int i = 0; i < count; i++) {
        dfs(neighbors[i].x, neighbors[i].y, maze);
        maze[x][y] = PATH;
    }
}

int main() {
    srand(time(NULL));

    int **maze = malloc(WIDTH * sizeof(int *));
    for (int i = 0; i < WIDTH; i++) {
        maze[i] = calloc(HEIGHT, sizeof(int));
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = WALL;
        }
    }

    int start_x = rand() % HEIGHT;
    int start_y = rand() % WIDTH;
    maze[start_x][start_y] = PATH;

    dfs(start_x, start_y, maze);

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == 0 || i == WIDTH - 1 || j == 0 || j == HEIGHT - 1) {
                printf("%c ", WALL);
            } else {
                printf("%c ", maze[i][j] == PATH ? ' ' : '#');
            }
        }
        printf("\n");
    }

    for (int i = 0; i < WIDTH; i++) {
        free(maze[i]);
    }
    free(maze);

    return 0;
}