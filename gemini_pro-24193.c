//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define HEIGHT 10
#define WIDTH 10
#define WALL '#'
#define PASSAGE ' '
#define START 'S'
#define END 'E'

void init_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j] = WALL;
        }
    }
}

void generate_maze(char maze[HEIGHT][WIDTH]) {
    srand(time(NULL));
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    maze[y][x] = PASSAGE;
    int directions[4] = {0, 1, 2, 3};
    while (1) {
        int num_directions = 4;
        for (int i = 0; i < num_directions; ++i) {
            int dir = directions[i];
            int nx = x + (dir % 2) * (dir - 1);
            int ny = y + (dir / 2) * (2 - dir);
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == WALL) {
                maze[y][x] |= (1 << dir);
                maze[ny][nx] = PASSAGE;
                x = nx;
                y = ny;
                break;
            } else {
                directions[i] = directions[num_directions - 1];
                --num_directions;
            }
        }
        if (num_directions == 0) {
            break;
        }
    }
}

void print_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char maze[HEIGHT][WIDTH];
    init_maze(maze);
    generate_maze(maze);
    print_maze(maze);
    return 0;
}