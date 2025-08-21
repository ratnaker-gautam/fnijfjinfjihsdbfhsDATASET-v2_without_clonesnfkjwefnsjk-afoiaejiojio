//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21
#define WALL '#'
#define SPACE ' '

char maze[MAZE_HEIGHT][MAZE_WIDTH];

void initialize_maze() {
    for (int h = 0; h < MAZE_HEIGHT; h++) {
        for (int w = 0; w < MAZE_WIDTH; w++) {
            if (h % 2 == 0 || w % 2 == 0) {
                maze[h][w] = WALL;
            } else {
                maze[h][w] = SPACE;
            }
        }
    }
}

void generate_maze(int x, int y) {
    int dir[4][2] = { {0, 2}, {2, 0}, {0, -2}, {-2, 0} };
    int rand_dir;

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp[2] = { dir[i][0], dir[i][1] };
        dir[i][0] = dir[j][0];
        dir[i][1] = dir[j][1];
        dir[j][0] = temp[0];
        dir[j][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dir[i][0];
        int ny = y + dir[i][1];

        if (nx > 0 && ny > 0 && nx < MAZE_WIDTH && ny < MAZE_HEIGHT && maze[ny][nx] == SPACE) {
            maze[y + dir[i][1] / 2][x + dir[i][0] / 2] = SPACE; // Remove wall
            generate_maze(nx, ny);
        }
    }
}

void print_maze() {
    for (int h = 0; h < MAZE_HEIGHT; h++) {
        for (int w = 0; w < MAZE_WIDTH; w++) {
            putchar(maze[h][w]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    initialize_maze();
    generate_maze(1, 1); // Start generating from (1,1)
    print_maze();
    return 0;
}