//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.05
#define WHEEL_BASE 0.20
#define BODY_WIDTH 0.15
#define BODY_LENGTH 0.30

typedef struct {
    double x, y, theta;
} Vector;

void move(Vector* robot, double v, double w) {
    robot->x += v * cos(robot->theta);
    robot->y += v * sin(robot->theta);
    robot->theta += w;
}

void turn(Vector* robot, double w) {
    robot->theta += w;
}

void translate(Vector* robot, double v, double t) {
    double r = WHEEL_RADIUS;
    double b = WHEEL_BASE;
    double l = BODY_LENGTH;
    double w = BODY_WIDTH / 2.0;

    double alpha = atan2(v, w);
    double beta = atan2(w - v * cos(alpha), r - WHEEL_RADIUS * sin(alpha));

    double x = robot->x + v * cos(robot->theta) * t - r * sin(alpha) * t;
    double y = robot->y + v * sin(robot->theta) * t - r * cos(alpha) * t;

    robot->x = x + b * cos(beta) - l / 2.0 * sin(beta);
    robot->y = y + b * sin(beta) + l / 2.0 * cos(beta);
}

int main() {
    Vector robot;
    robot.x = 0.0;
    robot.y = 0.0;
    robot.theta = 0.0;

    int choice;
    double v, w, t;

    do {
        printf("Enter your choice:\n");
        printf("1. Move forward\n");
        printf("2. Turn left\n");
        printf("3. Turn right\n");
        printf("4. Translate\n");
        printf("5. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter velocity (m/s): ");
                scanf("%lf", &v);
                printf("Enter time (s): ");
                scanf("%lf", &t);
                move(&robot, v, 0.0);
                break;
            case 2:
                printf("Enter angular velocity (rad/s): ");
                scanf("%lf", &w);
                turn(&robot, w);
                break;
            case 3:
                printf("Enter angular velocity (rad/s): ");
                scanf("%lf", &w);
                turn(&robot, -w);
                break;
            case 4:
                printf("Enter velocity (m/s): ");
                scanf("%lf", &v);
                printf("Enter time (s): ");
                scanf("%lf", &t);
                printf("Enter angular velocity (rad/s): ");
                scanf("%lf", &w);
                translate(&robot, v, t);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }

        printf("Current position: (%lf, %lf)\n", robot.x, robot.y);
        printf("Current orientation: %lf rad\n", robot.theta);
    } while(1);

    return 0;
}