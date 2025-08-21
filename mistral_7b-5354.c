//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 15
#define HEIGHT 15
#define CHANNEL 1

bool grid[WIDTH][HEIGHT];
bool visited[WIDTH][HEIGHT];
int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, 1, 0, -1};

bool is_valid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

void dfs(int x, int y) {
    visited[x][y] = true;
    grid[x][y] = true;

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];
        if (is_valid(nx, ny) && !visited[nx][ny] && grid[nx][ny]) {
            dfs(nx, ny);
        }
    }
}

bool percolates(void) {
    int x, y;
    if (WIDTH * HEIGHT <= CHANNEL) {
        return true;
    }

    srand(time(NULL));
    x = rand() % WIDTH;
    y = rand() % HEIGHT;

    if (!grid[x][y]) {
        dfs(x, y);
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (!visited[i][j] && !grid[i][j]) {
                    return false;
                }
            }
        }
        return true;
    }

    return false;
}

int main() {
    bool result;

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = false;
            visited[i][j] = false;
        }
    }

    result = percolates();

    if (result) {
        printf("Percolation successful!\n");
    } else {
        printf("Percolation failed.\n");
    }

    return 0;
}