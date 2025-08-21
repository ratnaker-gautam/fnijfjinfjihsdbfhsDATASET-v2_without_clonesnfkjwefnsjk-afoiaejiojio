//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double theta;
} robot;

robot create_robot(double x, double y, double theta) {
    robot r;
    r.x = x;
    r.y = y;
    r.theta = theta;
    return r;
}

void move_robot(robot* r, double v, double w) {
    double delta_x = v * cos(r->theta) * 0.1;
    double delta_y = v * sin(r->theta) * 0.1;
    double delta_theta = w * 0.1;

    r->x += delta_x;
    r->y += delta_y;
    r->theta += delta_theta;

    if (r->theta > 2 * PI) {
        r->theta -= 2 * PI;
    } else if (r->theta < 0) {
        r->theta += 2 * PI;
    }
}

void draw_robot(robot r, int field_width, int field_height) {
    int x = (int)r.x;
    int y = (int)r.y;

    if (x < 0) {
        x = field_width - 1;
    } else if (x >= field_width) {
        x = 0;
    }

    if (y < 0) {
        y = field_height - 1;
    } else if (y >= field_height) {
        y = 0;
    }

    printf("O");
}

int main() {
    robot r = create_robot(0, 0, 0);
    int field_width = 50;
    int field_height = 50;

    for (int i = 0; i < 100; i++) {
        move_robot(&r, 0.1, 0.1);
        draw_robot(r, field_width, field_height);
    }

    return 0;
}