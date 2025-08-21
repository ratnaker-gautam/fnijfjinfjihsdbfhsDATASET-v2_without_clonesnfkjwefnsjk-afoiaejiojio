//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

void print_maze(char maze[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(char maze[10][10]) {
    int start_x = rand() % 10;
    int start_y = rand() % 10;
    maze[start_x][start_y] = 'S';

    int dir_x = 0;
    int dir_y = 1;

    while (1) {
        int x = start_x + dir_x;
        int y = start_y + dir_y;

        if (x < 0 || x >= 10 || y < 0 || y >= 10) {
            dir_x = -dir_x;
            dir_y = -dir_y;
        } else if (maze[x][y] == '#') {
            dir_x = -dir_x;
            dir_y = -dir_y;
        } else if (maze[x][y] == 'E') {
            maze[x][y] = '.';
            break;
        } else {
            maze[x][y] = '.';
        }

        start_x = x;
        start_y = y;
    }
}

int main() {
    srand(time(NULL));

    char maze[10][10];
    generate_maze(maze);
    print_maze(maze);

    return 0;
}