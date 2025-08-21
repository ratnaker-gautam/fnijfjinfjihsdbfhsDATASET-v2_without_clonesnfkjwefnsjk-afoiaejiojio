//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, theta;
    double v, w;
} robot;

void move(robot *r, double v, double w) {
    double delta_x = v * cos(r->theta) * 0.1;
    double delta_y = v * sin(r->theta) * 0.1;
    double delta_theta = w * 0.1;

    r->x += delta_x;
    r->y += delta_y;
    r->theta += delta_theta;
}

void turn(robot *r, double angle) {
    double delta_theta = angle * 0.1;
    r->theta += delta_theta;
}

int main() {
    srand(time(NULL));

    robot r = {0, 0, 0, 0, 0};

    while (1) {
        printf("Enter command (f for forward, b for backward, l for left, r for right, s for stop): ");
        char command = getchar();

        if (command == 'f') {
            move(&r, 0.2, 0);
        } else if (command == 'b') {
            move(&r, -0.2, 0);
        } else if (command == 'l') {
            turn(&r, -0.2);
        } else if (command == 'r') {
            turn(&r, 0.2);
        } else if (command =='s') {
            r.v = 0;
            r.w = 0;
        } else {
            printf("Invalid command\n");
        }

        printf("Current position: (%lf, %lf)\n", r.x, r.y);
        printf("Current orientation: %lf\n", r.theta);
    }

    return 0;
}