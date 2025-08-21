//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 0.5
#define MIN_SPEED 0.1
#define DISTANCE 0.1
#define ROTATION 0.1

double get_distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

double get_angle(double x1, double y1, double x2, double y2) {
    return atan2(y2 - y1, x2 - x1);
}

void move(double speed, double direction, double *x, double *y) {
    *x += speed * cos(direction);
    *y += speed * sin(direction);
}

void rotate(double speed, double *x, double *y, double *angle) {
    *angle += speed;
    double new_x = *x + DISTANCE * cos(*angle);
    double new_y = *y + DISTANCE * sin(*angle);
    *x = new_x;
    *y = new_y;
}

int main() {
    srand(time(NULL));
    double x = rand() % 100 - 50;
    double y = rand() % 100 - 50;
    double angle = rand() % 360;

    while (1) {
        system("clear");
        printf("X: %.2f Y: %.2f Angle: %.2f\n", x, y, angle);

        double distance = DISTANCE;
        double rotation = ROTATION;
        double speed = MIN_SPEED + (MAX_SPEED - MIN_SPEED) * rand() / (RAND_MAX + 1.0);

        move(speed, angle, &x, &y);
        rotate(rotation, &x, &y, &angle);

        if (get_distance(0, 0, x, y) < DISTANCE || get_distance(x, y, 100, 100) < DISTANCE) {
            printf("Robot hit the wall!\n");
            break;
        }

        usleep(100000);
    }

    return 0;
}