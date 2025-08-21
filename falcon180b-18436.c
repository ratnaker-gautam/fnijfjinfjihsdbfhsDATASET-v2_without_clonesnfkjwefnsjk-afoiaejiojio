//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, theta;
} Vector;

void move(Vector *pos, Vector *vel, double dt) {
    vel->x += cos(pos->theta) * 10;
    vel->y += sin(pos->theta) * 10;

    pos->x += vel->x * dt;
    pos->y += vel->y * dt;

    if (pos->x < 0) {
        pos->x = 0;
        vel->x = 0;
    } else if (pos->x > 100) {
        pos->x = 100;
        vel->x = 0;
    }

    if (pos->y < 0) {
        pos->y = 0;
        vel->y = 0;
    } else if (pos->y > 100) {
        pos->y = 100;
        vel->y = 0;
    }
}

void turn(Vector *pos, Vector *vel, double dt) {
    vel->theta += 0.1;
    pos->theta += vel->theta * dt;
}

int main() {
    srand(time(NULL));

    double dt = 0.1;
    Vector pos = {50, 50, 0};
    Vector vel = {0, 0, 0};

    while (1) {
        move(&pos, &vel, dt);
        turn(&pos, &vel, dt);

        printf("%.2f %.2f %.2f\n", pos.x, pos.y, pos.theta);
        fflush(stdout);

        usleep(100000);
    }

    return 0;
}