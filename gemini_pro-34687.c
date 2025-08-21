//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: scalable
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>

#define W 100
#define H 100

int maze[H][W];
int visited[H][W];

void initMaze() {
    srand(time(NULL));
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            maze[i][j] = 0;
            visited[i][j] = 0;
        }
    }
}

void visitCell(int x, int y) {
    if (x >= 0 && x < W && y >= 0 && y < H && !visited[y][x]) {
        visited[y][x] = 1;
        maze[y][x] = 1;

        int options[4] = {0, 1, 2, 3};
        for (int i = 0; i < 4; i++) {
            int index = rand() % 4;
            int tmp = options[i];
            options[i] = options[index];
            options[index] = tmp;
        }

        for (int i = 0; i < 4; i++) {
            switch (options[i]) {
                case 0:
                    visitCell(x - 2, y);
                    break;
                case 1:
                    visitCell(x + 2, y);
                    break;
                case 2:
                    visitCell(x, y - 2);
                    break;
                case 3:
                    visitCell(x, y + 2);
                    break;
            }
        }
    }
}

int main() {
    initMaze();
    visitCell(rand() % W, rand() % H);

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            printf("%c", maze[i][j] ? '#' : '.');
        }
        printf("\n");
    }

    return 0;
}