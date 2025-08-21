//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 31
#define HEIGHT 21

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int x, y, dx[4] = {-1, 0, 1, 0}, dy[4] = {0, 1, 0, -1};

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1)
                printf("%c", i == 0 || j == 0 ? '#' : '.');
            else
                printf("%c", maze[i][j] == ' ' ? '.' : maze[i][j]);
        }
        printf("\n");
    }
}

void dfs(int current_x, int current_y) {
    visited[current_x][current_y] = 1;
    maze[current_x][current_y] = ' ';

    int i;
    for (i = 0; i < 4; i++) {
        int next_x = current_x + dx[i], next_y = current_y + dy[i];

        if (next_x >= 0 && next_x < HEIGHT && next_y >= 0 && next_y < WIDTH && !visited[next_x][next_y]) {
            maze[next_x][next_y] = ' ';
            dfs(next_x, next_y);
        }
    }
}

int main() {
    srand(time(NULL));

    for (x = 0; x < HEIGHT; x++) {
        for (y = 0; y < WIDTH; y++) {
            maze[x][y] = '#';
            visited[x][y] = 0;
        }
    }

    x = rand() % HEIGHT, y = rand() % WIDTH;
    dfs(x, y);

    print_maze();

    return 0;
}