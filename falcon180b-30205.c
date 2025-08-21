//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, theta;
} Vector;

Vector forward(Vector v, double d) {
    Vector u = {v.x + cos(v.theta) * d, v.y + sin(v.theta) * d};
    return u;
}

Vector rotate(Vector v, double theta) {
    Vector u = {v.x, v.y, v.theta + theta};
    return u;
}

double distance(Vector a, Vector b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    srand(time(NULL));

    Vector robot = {0, 0, 0};
    Vector target = {10, 10, 0};

    while (distance(robot, target) > 0.1) {
        double d = (rand() % 101) / 100.0;
        Vector next = forward(robot, d);

        if (distance(next, target) < distance(robot, target)) {
            robot = next;
        } else {
            double angle = (rand() % 101) / 100.0 * PI;
            Vector dir = rotate(robot, angle);
            next = forward(robot, d);

            while (distance(next, target) > distance(robot, target)) {
                next = forward(next, 0.1);
            }

            robot = next;
        }

        printf("%.2f %.2f %.2f\n", robot.x, robot.y, robot.theta);
        usleep(100000);
    }

    printf("Reached target!\n");

    return 0;
}