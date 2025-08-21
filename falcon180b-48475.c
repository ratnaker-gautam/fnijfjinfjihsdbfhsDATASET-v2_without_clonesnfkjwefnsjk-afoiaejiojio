//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define NUM_ROOMS 5
#define NUM_GHOSTS 3
#define NUM_PEOPLE 2

enum {
    EMPTY = 0,
    WALL = 1,
    ROOM = 2,
    GHOST = 3,
    PERSON = 4
};

void init_maze(char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = WALL;
        }
    }
    for (i = 0; i < NUM_ROOMS; i++) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (maze[x][y]!= EMPTY);
        maze[x][y] = ROOM;
    }
    for (i = 0; i < NUM_GHOSTS; i++) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (maze[x][y]!= EMPTY);
        maze[x][y] = GHOST;
    }
    for (i = 0; i < NUM_PEOPLE; i++) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (maze[x][y]!= EMPTY);
        maze[x][y] = PERSON;
    }
}

void print_maze(const char maze[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            switch (maze[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case ROOM:
                    printf("R");
                    break;
                case GHOST:
                    printf("G");
                    break;
                case PERSON:
                    printf("P");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[ROWS][COLS];
    init_maze(maze);
    print_maze(maze);
    return 0;
}