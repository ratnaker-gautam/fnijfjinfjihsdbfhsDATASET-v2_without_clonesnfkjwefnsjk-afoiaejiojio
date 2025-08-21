//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    double theta;
    double v;
    double w;
} Wheel;

void move_robot(double x, double y, double theta, double v, double w, int steps) {
    Point robot = {x, y};
    Wheel wheel = {theta, v, w};

    for (int i = 0; i < steps; i++) {
        double delta_theta = wheel.theta + (2 * PI / steps) * i;
        double delta_x = cos(delta_theta) * wheel.v * (1 - pow(sin(delta_theta), 2));
        double delta_y = sin(delta_theta) * wheel.v;

        robot.x += delta_x;
        robot.y += delta_y;

        wheel.theta = delta_theta;
    }
}

int main() {
    srand(time(NULL));

    double x = rand() % 100;
    double y = rand() % 100;
    double theta = rand() % 360;
    double v = rand() % 10 + 1;
    double w = rand() % 10 + 1;
    int steps = rand() % 100 + 1;

    move_robot(x, y, theta, v, w, steps);

    printf("Robot moved from (%lf, %lf) to (%lf, %lf) in %d steps.\n", x, y, x + v * cos(theta), y + v * sin(theta), steps);

    return 0;
}