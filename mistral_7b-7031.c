//MISTRAL-7B DATASET v1.0 Category: Pathfinding algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x, y;
} Point;

bool is_valid(int grid[WIDTH][HEIGHT], int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && grid[x][y] != -1;
}

void bfs(int grid[WIDTH][HEIGHT], int start_x, int start_y, int end_x, int end_y) {
    bool visited[WIDTH][HEIGHT];
    memset(visited, false, sizeof(visited));

    Point queue[WIDTH * HEIGHT];
    int front = 0, rear = 0;

    visited[start_x][start_y] = true;
    queue[rear++] = (Point){start_x, start_y};

    int dx[4] = {1, 0, -1, 0};
    int dy[4] = {0, 1, 0, -1};

    while (front < rear) {
        Point current = queue[front++];

        if (current.x == end_x && current.y == end_y) {
            printf("Path found: (%d, %d) -> (%d, %d)\n", start_x, start_y, end_x, end_y);
            return;
        }

        for (int i = 0; i < 4; ++i) {
            int new_x = current.x + dx[i];
            int new_y = current.y + dy[i];

            if (is_valid(grid, new_x, new_y)) {
                grid[new_x][new_y] = grid[current.x][current.y] + 1;
                queue[rear++] = (Point){new_x, new_y};
                visited[new_x][new_y] = true;
            }
        }
    }

    printf("Path not found.\n");
}

int main() {
    int grid[WIDTH][HEIGHT] = {
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 0, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 0, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 0, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 0, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 0, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0}
    };

    bfs(grid, 0, 0, WIDTH - 1, HEIGHT - 1);

    return 0;
}