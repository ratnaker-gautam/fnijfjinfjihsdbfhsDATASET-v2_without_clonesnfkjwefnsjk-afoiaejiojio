//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

bool maze[HEIGHT][WIDTH];
int x, y;

void recursive_maze_generation(int current_x, int current_y) {
    if (maze[current_x][current_y] == false) {
        maze[current_x][current_y] = true;
        int dx[4] = {-2, 2, 2, -2};
        int dy[4] = {-2, -2, 2, 2};

        for (int i = 0; i < 4; i++) {
            int next_x = current_x + dx[i];
            int next_y = current_y + dy[i];

            if (next_x >= 0 && next_x < HEIGHT && next_y >= 0 && next_y < WIDTH && maze[next_x][next_y] == false) {
                maze[(current_x + dx[i]/2)][(current_y + dy[i]/2)] = true;
                recursive_maze_generation(next_x, next_y);
            }
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(maze[i][j] ? "  " : " x ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = true;
        }
    }

    x = rand() % HEIGHT;
    y = rand() % WIDTH;
    maze[x][y] = false;

    recursive_maze_generation(x, y);
    printf("Generated Maze:\n");
    print_maze();

    return 0;
}