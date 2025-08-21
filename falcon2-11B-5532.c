//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
    double theta;
} point_t;

void rotate(point_t *point, double angle) {
    point->theta += angle;
}

void move(point_t *point, double dx, double dy) {
    point->x += dx;
    point->y += dy;
}

int main() {
    point_t start = {0.0, 0.0, 0.0};
    point_t goal = {10.0, 10.0, 0.0};

    double angle = 0.0;
    double dx = 0.0;
    double dy = 0.0;

    while (start.x!= goal.x || start.y!= goal.y) {
        rotate(&start, angle);
        move(&start, dx, dy);

        if (start.x >= goal.x) {
            angle += 90.0;
        } else if (start.x < goal.x) {
            angle -= 90.0;
        }

        if (start.y >= goal.y) {
            dx += 10.0;
        } else if (start.y < goal.y) {
            dx -= 10.0;
        }

        if (start.y >= goal.y) {
            dy += 10.0;
        } else if (start.y < goal.y) {
            dy -= 10.0;
        }
    }

    printf("Reached goal!\n");

    return 0;
}