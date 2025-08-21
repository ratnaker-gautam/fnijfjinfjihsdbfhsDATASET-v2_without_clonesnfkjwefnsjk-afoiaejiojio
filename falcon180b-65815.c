//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100
#define WIDTH 10
#define HEIGHT 10

int maze[HEIGHT][WIDTH];
int start_x = 0, start_y = 0;
int end_x = WIDTH-1, end_y = HEIGHT-1;

void generate_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    maze[0][0] = 0;
    maze[0][WIDTH-1] = 0;
    maze[HEIGHT-1][0] = 0;
    maze[HEIGHT-1][WIDTH-1] = 0;
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void find_path(int x, int y) {
    int dx[] = {-1, 0, 1, 0};
    int dy[] = {0, 1, 0, -1};
    int i, j, k;
    int path_x, path_y;

    if (x == end_x && y == end_y) {
        printf("Path found!\n");
        return;
    }

    for (i = 0; i < 4; i++) {
        path_x = x + dx[i];
        path_y = y + dy[i];

        if (path_x >= 0 && path_x < HEIGHT && path_y >= 0 && path_y < WIDTH) {
            if (maze[path_x][path_y] == 0) {
                maze[path_x][path_y] = 1;
                find_path(path_x, path_y);
                maze[path_x][path_y] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();

    find_path(start_x, start_y);

    return 0;
}