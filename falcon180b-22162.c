//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 10.0
#define TURN_RATE 0.1

typedef struct {
    double x;
    double y;
    double theta;
    double v;
    double w;
} Robot;

void move(Robot *robot, double dx, double dy) {
    double r = sqrt(dx*dx + dy*dy);
    double vx = dx / r * MAX_SPEED;
    double vy = dy / r * MAX_SPEED;
    double vw = TURN_RATE * atan2(vy, vx);
    robot->v = vx;
    robot->w = vw;
    robot->x += vx * robot->v;
    robot->y += vy * robot->v;
    robot->theta += vw * robot->v;
}

void turn(Robot *robot, double dtheta) {
    robot->w = TURN_RATE * dtheta;
    robot->theta += robot->w * robot->v;
}

void stop(Robot *robot) {
    robot->v = 0.0;
    robot->w = 0.0;
}

int main() {
    Robot robot;
    robot.x = 0.0;
    robot.y = 0.0;
    robot.theta = 0.0;
    robot.v = 0.0;
    robot.w = 0.0;

    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Move\n");
        printf("2. Turn\n");
        printf("3. Stop\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the distance to move (m): ");
                double dx = 0.0, dy = 0.0;
                scanf("%lf %lf", &dx, &dy);
                move(&robot, dx, dy);
                break;
            case 2:
                printf("Enter the turn angle (rad): ");
                double dtheta = 0.0;
                scanf("%lf", &dtheta);
                turn(&robot, dtheta);
                break;
            case 3:
                stop(&robot);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

        printf("Current position: (%.2f, %.2f), orientation: %.2f\n", robot.x, robot.y, robot.theta);
    } while (choice!= 4);

    return 0;
}