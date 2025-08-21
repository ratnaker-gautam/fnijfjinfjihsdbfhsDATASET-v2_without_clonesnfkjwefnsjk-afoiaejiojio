//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265359
#define WHEEL_RADIUS 0.03
#define WHEEL_BASE 0.2
#define MAX_SPEED 0.2
#define MAX_FORCE 0.5

typedef struct {
    double x, y, theta;
    double v, omega;
} Vehicle;

void draw_vehicle(Vehicle v) {
    double r = v.theta * WHEEL_RADIUS + WHEEL_BASE;
    double cx = v.x + r * cos(v.theta);
    double cy = v.y + r * sin(v.theta);
    double sx = cx + r * cos(v.theta + PI / 2);
    double sy = cy + r * sin(v.theta + PI / 2);
    printf("%.2f %.2f l %.2f %.2f l %.2f %.2f l %.2f %.2f c\n",
           v.x, v.y, cx, cy, sx, sy, cx, cy);
}

void move_vehicle(Vehicle *v, double dt) {
    double force = MAX_FORCE;
    if (fabs(v->v) > MAX_SPEED) {
        force = -force;
    }
    double torque = force * WHEEL_RADIUS;
    v->v += force * cos(v->theta) * dt;
    v->omega += torque / (2 * WHEEL_RADIUS) * dt;
    v->theta += v->omega * dt;
    if (v->theta < 0) {
        v->theta += 2 * PI;
    } else if (v->theta > 2 * PI) {
        v->theta -= 2 * PI;
    }
}

int main() {
    srand(time(NULL));
    Vehicle v = {0, 0, 0, 0, 0};
    draw_vehicle(v);
    while (1) {
        char c = getchar();
        if (c == 'w') {
            v.theta += PI / 8;
        } else if (c =='s') {
            v.theta -= PI / 8;
        } else if (c == 'a') {
            v.theta += PI / 16;
        } else if (c == 'd') {
            v.theta -= PI / 16;
        }
        move_vehicle(&v, 0.01);
        draw_vehicle(v);
    }
    return 0;
}