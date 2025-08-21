//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25

typedef struct {
    int x, y;
} position_t;

typedef struct {
    position_t start, end;
} maze_t;

void create_maze(maze_t *maze) {
    int i, j;

    for (i = 0; i < WINDOW_HEIGHT; i++) {
        for (j = 0; j < WINDOW_WIDTH; j++) {
            if (i == 0 || i == WINDOW_HEIGHT - 1 || j == 0 || j == WINDOW_WIDTH - 1) {
                maze->start.x = j;
                maze->start.y = i;
                maze->end.x = j;
                maze->end.y = i;
                break;
            }
            maze->start.x = j;
            maze->start.y = i;
            if (rand() % 2) {
                maze->end.x = j;
                maze->end.y = i;
            } else {
                maze->end.x = j + (rand() % 3) - 1;
                maze->end.y = i + (rand() % 3) - 1;
            }
            break;
        }
    }
}

void draw_maze(maze_t *maze) {
    int i, j;

    for (i = 0; i < WINDOW_HEIGHT; i++) {
        for (j = 0; j < WINDOW_WIDTH; j++) {
            if (maze->start.x == j && maze->start.y == i) {
                printf("S");
            } else if (maze->end.x == j && maze->end.y == i) {
                printf("E");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void move(position_t *position, char direction) {
    switch (direction) {
        case 'U':
            position->y--;
            break;
        case 'D':
            position->y++;
            break;
        case 'L':
            position->x--;
            break;
        case 'R':
            position->x++;
            break;
    }
}

int main() {
    maze_t maze;
    position_t start, end;

    create_maze(&maze);
    draw_maze(&maze);

    start.x = 10;
    start.y = 10;
    end.x = 10;
    end.y = 10;

    while (1) {
        move(&start, getchar());
        draw_maze(&maze);

        if (start.x == end.x && start.y == end.y) {
            break;
        }
    }

    return 0;
}