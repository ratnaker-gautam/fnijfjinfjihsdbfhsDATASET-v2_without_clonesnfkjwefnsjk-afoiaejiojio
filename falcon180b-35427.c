//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define PATH_COLOR 1
#define WALL_COLOR 0

void generate_maze(int maze[HEIGHT][WIDTH], int x, int y) {
    int directions[4] = { 0, 1, 0, -1 };
    int path_x = x, path_y = y;
    int wall_x, wall_y;
    int count = 0;
    int path_count = 0;
    int path_length = 0;
    int path_index = rand() % 4;

    while (count < 100) {
        directions[path_index] = rand() % 4;
        path_x += directions[path_index];
        path_y += directions[path_index];
        count++;

        if (path_x < 0 || path_x >= HEIGHT || path_y < 0 || path_y >= WIDTH) {
            path_index = (path_index + 1) % 4;
        }

        if (maze[path_y][path_x] == WALL_COLOR) {
            maze[path_y][path_x] = PATH_COLOR;
            path_count++;
            path_length = 0;
        } else {
            path_length++;
        }

        if (path_length > 10) {
            path_index = (path_index + 1) % 4;
            path_length = 0;
        }
    }
}

void print_maze(int maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == WALL_COLOR) {
                printf("#");
            } else if (maze[i][j] == PATH_COLOR) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int maze[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL_COLOR;
        }
    }

    int start_x = rand() % HEIGHT;
    int start_y = rand() % WIDTH;
    maze[start_x][start_y] = PATH_COLOR;

    generate_maze(maze, start_x, start_y);

    print_maze(maze);

    return 0;
}