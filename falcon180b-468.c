//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define WHEEL_BASE 0.3
#define WHEEL_RADIUS 0.05
#define MAX_SPEED 0.5
#define MAX_ANGLE_SPEED 4.0

struct Vector {
    double x;
    double y;
};

void move(double speed, double angle, double *x, double *y) {
    double newX = *x + speed * cos(angle);
    double newY = *y + speed * sin(angle);
    *x = newX;
    *y = newY;
}

void turn(double angle, double *x, double *y) {
    double newX = *x + WHEEL_BASE * cos(angle);
    double newY = *y + WHEEL_BASE * sin(angle);
    *x = newX;
    *y = newY;
}

int main() {
    double x = 0.0;
    double y = 0.0;
    double angle = 0.0;
    double speed = 0.0;

    srand(time(NULL));

    while (1) {
        printf("Enter command (f for forward, b for backward, l for left, r for right, s for stop): ");
        char command = getchar();

        switch (command) {
            case 'f':
                speed = MAX_SPEED;
                break;
            case 'b':
                speed = -MAX_SPEED;
                break;
            case 'l':
                angle = -MAX_ANGLE_SPEED;
                break;
            case 'r':
                angle = MAX_ANGLE_SPEED;
                break;
            case's':
                speed = 0.0;
                break;
            default:
                printf("Invalid command.\n");
        }

        move(speed, angle, &x, &y);
        printf("Current position: (%.2f, %.2f)\n", x, y);

        if (fabs(speed) > 0.01) {
            turn(angle, &x, &y);
        }

        usleep(100000);
    }

    return 0;
}