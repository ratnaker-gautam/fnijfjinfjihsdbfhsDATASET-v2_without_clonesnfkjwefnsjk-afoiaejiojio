//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define WIDTH 20
#define HEIGHT 20
#define MAX_STEPS 1000
#define MIN_STEPS 100
#define MAX_TURN 4
int maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];
int dx[] = {0, 0, 1, -1};
int dy[] = {1, -1, 0, 0};
void gen_maze() {
    srand(time(NULL));
    int x, y, step = 0;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = 1;
            visited[y][x] = 0;
        }
    }
    while (step < MAX_STEPS) {
        int i, j, x1, y1, x2, y2;
        int turns = 0;
        x1 = rand() % WIDTH;
        y1 = rand() % HEIGHT;
        for (i = 0; i < 4; i++) {
            x2 = x1 + dx[i];
            y2 = y1 + dy[i];
            if (x2 >= 0 && x2 < WIDTH && y2 >= 0 && y2 < HEIGHT && maze[y2][x2] == 1 && visited[y2][x2] == 0) {
                x1 = x2;
                y1 = y2;
                turns++;
            }
        }
        if (turns == MAX_TURN) {
            break;
        }
        visited[y1][x1] = 1;
        step++;
        maze[y1][x1] = 0;
        for (i = 0; i < 4; i++) {
            x2 = x1 + dx[i];
            y2 = y1 + dy[i];
            if (x2 >= 0 && x2 < WIDTH && y2 >= 0 && y2 < HEIGHT && maze[y2][x2] == 1 && visited[y2][x2] == 0) {
                maze[y2][x2] = 0;
                visited[y2][x2] = 1;
                break;
            }
        }
    }
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (visited[y][x] == 0) {
                maze[y][x] = 0;
            }
        }
    }
}
int main() {
    gen_maze();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == 1) {
                printf(" *");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    return 0;
}