//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ROBOTS 10
#define MAX_MOVES 100
#define MAX_SPEED 10

struct Robot {
    int x, y;
    int speed;
    int direction;
};

void init_robot(struct Robot *r) {
    r->x = rand() % 100;
    r->y = rand() % 100;
    r->speed = rand() % MAX_SPEED + 1;
    r->direction = rand() % 4; // 0 = up, 1 = down, 2 = left, 3 = right
}

void move_robot(struct Robot *r) {
    switch (r->direction) {
        case 0: // up
            r->y -= r->speed;
            break;
        case 1: // down
            r->y += r->speed;
            break;
        case 2: // left
            r->x -= r->speed;
            break;
        case 3: // right
            r->x += r->speed;
            break;
    }
}

void draw_robot(struct Robot r) {
    printf("Robot at (%d, %d)\n", r.x, r.y);
}

int main() {
    srand(time(NULL));

    struct Robot robots[MAX_ROBOTS];

    for (int i = 0; i < MAX_ROBOTS; i++) {
        init_robot(&robots[i]);
    }

    int moves = 0;

    while (moves < MAX_MOVES) {
        for (int i = 0; i < MAX_ROBOTS; i++) {
            move_robot(&robots[i]);

            if (robots[i].x < 0 || robots[i].x >= 100 ||
                robots[i].y < 0 || robots[i].y >= 100) {
                // Robot has reached the edge of the grid, reset its position
                init_robot(&robots[i]);
            }

            if (moves == 0) {
                draw_robot(robots[i]);
            }
        }

        moves++;
    }

    return 0;
}