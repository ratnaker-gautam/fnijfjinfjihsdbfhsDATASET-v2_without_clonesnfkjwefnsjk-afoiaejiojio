//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int is_wall(int x, int y, int maze[][20], int width, int height) {
    return maze[y][x] == 1;
}

void print_maze(int maze[][20], int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (is_wall(x, y, maze, width, height)) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int width = 20;
    int height = 20;
    int maze[height][width];
    int start_x, start_y;
    int end_x, end_y;

    srand(time(NULL));

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            maze[y][x] = rand() % 2;
        }
    }

    printf("Random Maze of size %dx%d:\n", width, height);
    print_maze(maze, width, height);

    start_x = rand() % width;
    start_y = rand() % height;
    end_x = rand() % width;
    end_y = rand() % height;

    if (start_x == end_x || start_y == end_y) {
        printf("Error: start and end points are the same.\n");
        return 1;
    }

    int dirs[4][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};

    int dirs_taken[4] = {0, 0, 0, 0};
    int path[width * height];

    path[0] = start_x * width + start_y;
    path[1] = end_x * width + end_y;

    int i = 2;
    while (i < width * height) {
        int next_x = path[i - 2] + dirs[dirs_taken[i - 2]][0];
        int next_y = path[i - 2] + dirs[dirs_taken[i - 2]][1];

        if (is_wall(next_x, next_y, maze, width, height) || next_x < 0 || next_x >= width || next_y < 0 || next_y >= height) {
            printf("Error: path is invalid.\n");
            return 1;
        }

        if (maze[next_y][next_x] == 1) {
            dirs_taken[i - 2]++;
        } else {
            maze[next_y][next_x] = 1;
            path[i] = next_x * width + next_y;
            i++;
        }
    }

    printf("Solution:\n");
    print_maze(maze, width, height);

    return 0;
}