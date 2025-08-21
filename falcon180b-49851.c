//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define ROOM_SIZE 5

enum {
    EMPTY = 0,
    WALL = 1,
    DOOR = 2,
    ROOM = 3
};

void generate_maze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = WALL;
        }
    }

    int x = rand() % ROWS;
    int y = rand() % COLS;

    maze[x][y] = ROOM;

    int k = 0;
    while (k < 10) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        int nx = x + dx * ROOM_SIZE;
        int ny = y + dy * ROOM_SIZE;

        if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && maze[nx][ny] == WALL) {
            maze[nx][ny] = DOOR;
            x = nx;
            y = ny;
            k++;
        }
    }
}

void print_maze(const char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == WALL) {
                printf("X");
            } else if (maze[i][j] == DOOR) {
                printf("D");
            } else if (maze[i][j] == ROOM) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);

    print_maze(maze);

    return 0;
}