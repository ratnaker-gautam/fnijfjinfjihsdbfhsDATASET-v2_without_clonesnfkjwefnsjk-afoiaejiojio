//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PATH_CHAR '.'
#define WALL_CHAR '#'

void generate_maze(char maze[HEIGHT][WIDTH]) {
    int x, y;
    srand(time(NULL));

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = WALL_CHAR;
        }
    }

    maze[0][0] = PATH_CHAR;
    maze[HEIGHT - 1][WIDTH - 1] = PATH_CHAR;

    int directions[4] = {0, 1, 0, -1};
    int dir = rand() % 4;

    int count = 0;
    while (count < HEIGHT * WIDTH / 2) {
        int nx, ny;
        do {
            nx = x + directions[dir] * 2;
            ny = y + directions[dir] * 2;
        } while (nx < 0 || ny < 0 || nx >= WIDTH || ny >= HEIGHT || maze[ny][nx] == PATH_CHAR);

        if (maze[ny][nx] == WALL_CHAR) {
            maze[ny][nx] = PATH_CHAR;
            maze[y + directions[dir]][x + directions[dir]] = PATH_CHAR;
            count++;
        }

        dir = (dir + 1) % 4;
    }
}

void print_maze(char maze[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    print_maze(maze);

    return 0;
}