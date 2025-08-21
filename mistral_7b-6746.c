//MISTRAL-7B DATASET v1.0 Category: Procedurally Generated Maze ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

void print_maze(int maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(maze[i][j] ? "  " : "##");
        }
        printf("\n");
    }
}

bool valid_move(int x, int y, int maze[WIDTH][HEIGHT]) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[x][y] == 0;
}

void dfs(int x, int y, int maze[WIDTH][HEIGHT]) {
    maze[x][y] = 1;

    int dx[4] = {-1, 1, 1, -1};
    int dy[4] = {-1, -1, 1, 1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (valid_move(nx, ny, maze)) {
            maze[nx][ny] = 1;
            dfs(nx, ny, maze);
        }
    }
}

void generate_maze(int maze[WIDTH][HEIGHT]) {
    srand(time(NULL));

    int start_x = rand() % WIDTH;
    int start_y = rand() % HEIGHT;

    maze[start_x][start_y] = 1;
    dfs(start_x, start_y, maze);
}

int main() {
    int maze[WIDTH][HEIGHT];

    generate_maze(maze);
    print_maze(maze);

    return 0;
}