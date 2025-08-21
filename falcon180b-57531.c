//Falcon-180B DATASET v1.0 Category: Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

void generate_maze(char maze[10][10], int start_x, int start_y, int end_x, int end_y) {
    int i, j, k, l;
    srand(time(NULL));
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    maze[start_y][start_x] = 0;
    maze[end_y][end_x] = 0;
    while (1) {
        int count = 0;
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 10; j++) {
                if (maze[i][j] == 1) {
                    count++;
                }
            }
        }
        if (count == 1) {
            break;
        }
        int x, y;
        do {
            x = rand() % 10;
            y = rand() % 10;
        } while (maze[y][x] == 0);
        maze[y][x] = 0;
    }
}

int main() {
    char maze[10][10];
    generate_maze(maze, 0, 0, 9, 9);
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
    return 0;
}