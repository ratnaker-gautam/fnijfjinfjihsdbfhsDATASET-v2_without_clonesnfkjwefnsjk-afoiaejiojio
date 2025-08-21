//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WHEEL_RADIUS 0.1 // in meters

typedef struct {
    double x, y, theta;
} Vector;

typedef struct {
    double v, omega;
} Velocity;

Vector robot_position;
Velocity robot_velocity;

double get_distance(Vector a, Vector b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

double get_angle(Vector a, Vector b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return atan2(dy, dx);
}

void move(double distance, double angle) {
    robot_position.x += distance * cos(angle);
    robot_position.y += distance * sin(angle);
    robot_velocity.v = distance * cos(angle);
    robot_velocity.omega = distance * sin(angle);
}

void rotate(double angle) {
    robot_velocity.omega = angle;
}

int main() {
    srand(time(NULL));
    robot_position.x = 0;
    robot_position.y = 0;
    robot_velocity.v = 0;
    robot_velocity.omega = 0;

    while (1) {
        printf("Enter command (f for forward, b for backward, l for left, r for right, q to quit): ");
        char command = getchar();

        if (command == 'f' || command == 'F') {
            double distance = 0.1;
            move(distance, robot_velocity.omega);
        } else if (command == 'b' || command == 'B') {
            double distance = -0.1;
            move(distance, robot_velocity.omega);
        } else if (command == 'l' || command == 'L') {
            double angle = PI / 4;
            rotate(angle);
        } else if (command == 'r' || command == 'R') {
            double angle = -PI / 4;
            rotate(angle);
        } else if (command == 'q' || command == 'Q') {
            break;
        } else {
            printf("Invalid command\n");
        }

        printf("Current position: (%lf, %lf)\n", robot_position.x, robot_position.y);
        printf("Current velocity: (%lf, %lf)\n", robot_velocity.v, robot_velocity.omega);
        printf("\n");
    }

    return 0;
}