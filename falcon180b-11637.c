//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10

int maze[HEIGHT][WIDTH];
int x, y, dir;

void generate_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = 1;
        }
    }
    srand(time(NULL));
    maze[0][0] = 0;
    while (1) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (x == 0 || x == HEIGHT - 1 || y == 0 || y == WIDTH - 1) {
            continue;
        }
        if (maze[x][y] == 1) {
            dir = rand() % 4;
            switch (dir) {
                case 0:
                    maze[x][y - 1] = 0;
                    break;
                case 1:
                    maze[x + 1][y] = 0;
                    break;
                case 2:
                    maze[x][y + 1] = 0;
                    break;
                case 3:
                    maze[x - 1][y] = 0;
                    break;
            }
        }
    }
}

void print_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf("  ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
}

int main() {
    int i, j;
    generate_maze();
    printf("Maze: \n");
    print_maze();
    printf("\n");
    return 0;
}