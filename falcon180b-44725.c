//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 40
#define WALL '#'
#define PATH '.'
#define PLAYER '@'
#define ENEMY 'E'
#define TREASURE '$'
#define STAIRS_UP 'U'
#define STAIRS_DOWN 'D'

typedef struct {
    int x;
    int y;
} Point;

void generate_maze(char maze[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            maze[i][j] = WALL;
        }
    }
    maze[0][0] = PATH;
    maze[MAX_ROWS - 1][MAX_COLS - 1] = STAIRS_DOWN;
    int count = 0;
    while (count < 10) {
        int x = rand() % MAX_ROWS;
        int y = rand() % MAX_COLS;
        if (maze[x][y] == WALL) {
            maze[x][y] = PATH;
            count++;
        }
    }
}

void print_maze(const char maze[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[MAX_ROWS][MAX_COLS];
    generate_maze(maze);
    print_maze(maze);
    return 0;
}