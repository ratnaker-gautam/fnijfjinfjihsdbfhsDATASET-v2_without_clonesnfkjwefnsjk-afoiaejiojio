//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define DOOR_ROWS 5
#define DOOR_COLS 10
#define ENTITY_ROWS 2
#define ENTITY_COLS 2

enum {
    WALL = '#',
    FLOOR = '.',
    DOOR = 'D',
    PLAYER = '@',
    ENTITY = 'E'
};

void print_maze(char maze[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            maze[i][j] = WALL;
        }
    }

    maze[0][0] = FLOOR;
    maze[ROWS - 1][COLS - 1] = FLOOR;

    int door_row = rand() % (ROWS - DOOR_ROWS) + DOOR_ROWS;
    int door_col = rand() % (COLS - DOOR_COLS) + DOOR_COLS;

    for (int i = door_row; i < door_row + DOOR_ROWS; i++) {
        for (int j = door_col; j < door_col + DOOR_COLS; j++) {
            maze[i][j] = DOOR;
        }
    }

    int player_row = rand() % ROWS;
    int player_col = rand() % COLS;

    maze[player_row][player_col] = PLAYER;

    int entity_row = rand() % ROWS;
    int entity_col = rand() % COLS;

    while (maze[entity_row][entity_col] == WALL) {
        entity_row = rand() % ROWS;
        entity_col = rand() % COLS;
    }

    maze[entity_row][entity_col] = ENTITY;

    print_maze(maze);

    return 0;
}