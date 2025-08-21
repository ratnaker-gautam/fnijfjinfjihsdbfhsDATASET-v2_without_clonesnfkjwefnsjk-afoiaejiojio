//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 30

typedef struct {
    int x;
    int y;
} Point;

void draw_maze(Point start, Point end) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == start.y && j == start.x) {
                printf("S");
            } else if (i == end.y && j == end.x) {
                printf("E");
            } else if (i == start.y || i == end.y) {
                printf("-");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Point start = {0, 0};
    Point end = {ROWS - 1, COLS - 1};

    while (start.x!= end.x || start.y!= end.y) {
        int direction = rand() % 4;
        int x_move = (direction % 2 == 0)? 0 : 1;
        int y_move = (direction % 2 == 0)? 1 : 0;
        int new_x = start.x + x_move;
        int new_y = start.y + y_move;

        if (new_x >= 0 && new_x < ROWS && new_y >= 0 && new_y < COLS &&!(new_x == start.x && new_y == start.y) &&!(new_x == end.x && new_y == end.y)) {
            start.x = new_x;
            start.y = new_y;
        }
    }

    draw_maze(start, end);

    return 0;
}