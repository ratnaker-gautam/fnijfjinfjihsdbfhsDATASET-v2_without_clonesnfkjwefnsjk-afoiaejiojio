//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25
#define START_X 0
#define START_Y 0
#define END_X WIDTH - 1
#define END_Y HEIGHT - 1

void generate_maze(char maze[HEIGHT][WIDTH]);
void print_maze(const char maze[HEIGHT][WIDTH]);
int find_path(char maze[HEIGHT][WIDTH], int x, int y, int dx, int dy);

int main() {
    srand(time(0));

    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    print_maze(maze);

    int path[1000];
    int path_size = find_path(maze, START_X, START_Y, END_X, END_Y);

    printf("Path length: %d\n", path_size);

    for (int i = 0; i < path_size; ++i) {
        printf("(%d, %d)\n", path[i] / WIDTH, path[i] % WIDTH);
    }

    return 0;
}

void generate_maze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            maze[y][x] = rand() % 2? '.' : '#';
        }
    }

    maze[0][0] = '.';
    maze[HEIGHT - 1][WIDTH - 1] = '.';
}

void print_maze(const char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int find_path(char maze[HEIGHT][WIDTH], int x, int y, int dx, int dy) {
    int path[1000];
    int path_size = 0;
    int nx = x, ny = y;

    while (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == '.') {
        path[path_size++] = ny * WIDTH + nx;
        nx += dx;
        ny += dy;
    }

    if (nx == dx && ny == dy) {
        path[path_size++] = ny * WIDTH + nx;
    }

    return path_size;
}