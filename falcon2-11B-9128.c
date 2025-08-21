//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 50
#define MAX_WALL 3
#define MAX_ROOM 10

struct maze {
    int x;
    int y;
    int dir;
    int room;
    int wall;
};

void init_maze(struct maze *maze);
void print_maze(struct maze *maze);
void move_maze(struct maze *maze);

int main() {
    struct maze maze;
    init_maze(&maze);
    printf("Initial maze: \n");
    print_maze(&maze);
    int i;
    for (i = 0; i < 100; i++) {
        move_maze(&maze);
        printf("Iteration %d: \n", i);
        print_maze(&maze);
    }
    return 0;
}

void init_maze(struct maze *maze) {
    int i, j;
    maze->x = 0;
    maze->y = 0;
    maze->dir = 0;
    maze->room = 0;
    maze->wall = 0;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            maze->wall = MAX_WALL;
        }
    }
}

void print_maze(struct maze *maze) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            switch (maze->wall) {
                case MAX_WALL:
                    printf("X");
                    break;
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("#");
                    break;
                case 2:
                    printf("O");
                    break;
            }
        }
        printf("\n");
    }
}

void move_maze(struct maze *maze) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (maze->wall == MAX_WALL) {
                maze->wall--;
            } else if (maze->wall == 0) {
                maze->wall = 1;
            } else if (maze->wall == 1) {
                maze->wall = 2;
            }
        }
    }
}