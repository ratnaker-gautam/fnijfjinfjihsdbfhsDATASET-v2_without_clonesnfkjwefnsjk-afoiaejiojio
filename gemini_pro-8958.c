//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

int maze[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];

void generate_maze() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
            visited[i][j] = false;
        }
    }

    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    visited[y][x] = true;

    while (true) {
        int directions[4] = {0, 1, 2, 3};

        for (int i = 0; i < 4; i++) {
            int d = directions[i];

            int nx = x + (d % 2 == 0 ? d - 1 : 0);
            int ny = y + (d % 2 == 1 ? d - 2 : 0);

            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !visited[ny][nx]) {
                maze[y][x] &= ~(1 << d);
                maze[ny][nx] &= ~(1 << (d ^ 2));
                visited[ny][nx] = true;
                x = nx;
                y = ny;
                break;
            }
        }

        if (x == 0 && y == 0) {
            break;
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] & 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    generate_maze();
    print_maze();
    return 0;
}