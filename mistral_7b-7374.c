//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 31
#define HEIGHT 21

int maze[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];
int x = 0, y = 0;

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(maze[j][i] == 0 ? "  " : "##");
        }
        printf("\n");
    }
}

void dfs(int current_x, int current_y) {
    visited[current_x][current_y] = 1;

    int next_x[] = {-2, -2, -2, 0, 0, 2, 2, 2};
    int next_y[] = {-1, 0, 1, -2, 2, -1, 0, 1};

    for (int i = 0; i < 8; i++) {
        int next_x_new = current_x + next_x[i];
        int next_y_new = current_y + next_y[i];

        if (next_x_new >= 0 && next_x_new < WIDTH && next_y_new >= 0 && next_y_new < HEIGHT && maze[next_x_new][next_y_new] == 0 && visited[next_x_new][next_y_new] == 0) {
            maze[next_x_new][next_y_new] = 1;
            dfs(next_x_new, next_y_new);
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    dfs(x, y);
    print_maze();

    return 0;
}