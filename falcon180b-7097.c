//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define DEG2RAD (PI/180.0)

typedef struct {
    double x, y, theta;
} Vector;

Vector robot_position;
Vector robot_velocity;
Vector robot_acceleration;

void init_robot() {
    robot_position.x = 0;
    robot_position.y = 0;
    robot_position.theta = 0;
    robot_velocity.x = 0;
    robot_velocity.y = 0;
    robot_velocity.theta = 0;
    robot_acceleration.x = 0;
    robot_acceleration.y = 0;
    robot_acceleration.theta = 0;
}

void update_robot(double dt) {
    robot_velocity.x += robot_acceleration.x * dt;
    robot_velocity.y += robot_acceleration.y * dt;
    robot_velocity.theta += robot_acceleration.theta * dt;

    robot_position.x += robot_velocity.x * dt;
    robot_position.y += robot_velocity.y * dt;
    robot_position.theta += robot_velocity.theta * dt;
}

void print_robot_position() {
    printf("Robot position: x = %.2f, y = %.2f, theta = %.2f\n", robot_position.x, robot_position.y, robot_position.theta);
}

void set_robot_acceleration(double ax, double ay, double at) {
    robot_acceleration.x = ax;
    robot_acceleration.y = ay;
    robot_acceleration.theta = at;
}

void set_robot_velocity(double vx, double vy, double vt) {
    robot_velocity.x = vx;
    robot_velocity.y = vy;
    robot_velocity.theta = vt;
}

void set_robot_position(double px, double py, double pt) {
    robot_position.x = px;
    robot_position.y = py;
    robot_position.theta = pt;
}

void main() {
    init_robot();

    set_robot_acceleration(0.5, 0, 0);
    set_robot_velocity(0, 0, 0);
    set_robot_position(0, 0, 0);

    double dt = 0.1;

    while(1) {
        update_robot(dt);
        print_robot_position();
        usleep(100000);
    }
}