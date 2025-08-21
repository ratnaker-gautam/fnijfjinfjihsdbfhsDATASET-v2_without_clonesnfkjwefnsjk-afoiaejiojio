//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25
#define DEPTH 5

typedef struct {
    int x, y;
} Point;

Point dungeon[WIDTH][HEIGHT];
bool visited[WIDTH][HEIGHT];

void carve(int x, int y, int depth) {
    visited[x][y] = true;
    if (depth > 0) {
        for (int i = -1; i <= 1; ++i) {
            for (int j = -1; j <= 1; ++j) {
                int nx = x + i, ny = y + j;
                if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !visited[nx][ny]) {
                    dungeon[nx][ny].x = x, dungeon[nx][ny].y = y;
                    carve(nx, ny, depth - 1);
                }
            }
        }
    } else {
        dungeon[x][y].x = -1, dungeon[x][y].y = -1;
    }
}

int main() {
    srand(time(NULL));
    memset(visited, false, sizeof(visited));

    int start_x = rand() % WIDTH, start_y = rand() % HEIGHT;
    carve(start_x, start_y, DEPTH);

    printf("\n");
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (dungeon[j][i].x == -1 && dungeon[j][i].y == -1) {
                printf("#");
            } else {
                printf(dungeon[j][i].x >= 0 ? " ." : " X ");
            }
        }
        printf("\n");
    }

    return 0;
}