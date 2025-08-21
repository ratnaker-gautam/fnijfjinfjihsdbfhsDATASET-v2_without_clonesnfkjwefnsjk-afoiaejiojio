//Falcon-180B DATASET v1.0 Category: Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define BOMB_COUNT 10
#define PLAYER_START_ROW 0
#define PLAYER_START_COL 0

enum {
    WALL = '#',
    EMPTY = '.',
    PLAYER = '@',
    BOMB = '*',
    FLAG = 'F'
};

void generate_maze(char maze[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            maze[i][j] = WALL;
        }
    }

    maze[PLAYER_START_ROW][PLAYER_START_COL] = EMPTY;

    srand(time(NULL));
    int count = 0;

    while (count < BOMB_COUNT) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        if (maze[row][col] == EMPTY) {
            maze[row][col] = BOMB;
            count++;
        }
    }
}

void print_maze(const char maze[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char maze[ROWS][COLS];

    generate_maze(maze);
    print_maze(maze);

    return 0;
}