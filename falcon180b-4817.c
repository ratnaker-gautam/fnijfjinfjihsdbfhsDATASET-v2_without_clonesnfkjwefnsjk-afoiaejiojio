//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROBOTS 5
#define MAX_STEPS 10

typedef struct {
    int x;
    int y;
    int dir;
    int steps;
} Robot;

void move_robot(Robot *r) {
    int dx = 0, dy = 0;
    switch (r->dir) {
        case 0:
            dx = 1;
            break;
        case 1:
            dy = 1;
            break;
        case 2:
            dx = -1;
            break;
        case 3:
            dy = -1;
            break;
    }
    r->x += dx;
    r->y += dy;
    r->steps++;
}

void draw_robot(Robot r) {
    printf("R%d (%d,%d) dir=%d steps=%d\n", r.x, r.y, r.dir, r.steps);
}

int main() {
    srand(time(NULL));
    Robot robots[NUM_ROBOTS];
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].x = rand() % 20;
        robots[i].y = rand() % 20;
        robots[i].dir = rand() % 4;
        robots[i].steps = 0;
    }
    int num_collisions = 0;
    while (num_collisions < NUM_ROBOTS * (NUM_ROBOTS - 1)) {
        for (int i = 0; i < NUM_ROBOTS; i++) {
            move_robot(&robots[i]);
            if (robots[i].steps > MAX_STEPS) {
                robots[i].x = rand() % 20;
                robots[i].y = rand() % 20;
                robots[i].dir = rand() % 4;
                robots[i].steps = 0;
            }
        }
        for (int i = 0; i < NUM_ROBOTS; i++) {
            for (int j = i + 1; j < NUM_ROBOTS; j++) {
                if (robots[i].x == robots[j].x && robots[i].y == robots[j].y) {
                    num_collisions++;
                    printf("Collision between R%d and R%d\n", i, j);
                }
            }
        }
    }
    return 0;
}