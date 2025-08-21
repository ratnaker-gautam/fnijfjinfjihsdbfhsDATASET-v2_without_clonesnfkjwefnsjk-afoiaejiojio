//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 100
#define MAX_TURN_SPEED 50

/* Define the structure of a robot */
typedef struct {
    double x, y;
    double velocity;
    double turn_velocity;
} Robot;

/* Initialize the robot */
void init_robot(Robot* robot, double x, double y, double v, double tv) {
    robot->x = x;
    robot->y = y;
    robot->velocity = v;
    robot->turn_velocity = tv;
}

/* Move the robot forward */
void move_robot(Robot* robot, double distance) {
    double dx = cos(robot->turn_velocity) * distance;
    double dy = sin(robot->turn_velocity) * distance;
    robot->x += dx;
    robot->y += dy;
}

/* Turn the robot */
void turn_robot(Robot* robot, double angle) {
    robot->turn_velocity += angle;
    while (robot->turn_velocity >= PI) {
        robot->turn_velocity -= 2 * PI;
    }
    while (robot->turn_velocity < -PI) {
        robot->turn_velocity += 2 * PI;
    }
}

/* Check if the robot has reached its destination */
int is_destination_reached(Robot* robot, double x, double y) {
    double dx = robot->x - x;
    double dy = robot->y - y;
    return (dx == 0 && dy == 0);
}

/* Main function */
int main() {
    /* Initialize the robot */
    Robot robot;
    init_robot(&robot, 0, 0, 0, 0);

    /* Set the destination */
    double destination_x = 10;
    double destination_y = 10;

    /* Move the robot to the destination */
    while (!is_destination_reached(&robot, destination_x, destination_y)) {
        /* Move forward */
        move_robot(&robot, MAX_SPEED);

        /* Turn towards the destination */
        double angle = atan2(destination_y - robot.y, destination_x - robot.x);
        turn_robot(&robot, angle);
    }

    /* Print the final position of the robot */
    printf("Final position: (%.2f, %.2f)\n", robot.x, robot.y);

    return 0;
}