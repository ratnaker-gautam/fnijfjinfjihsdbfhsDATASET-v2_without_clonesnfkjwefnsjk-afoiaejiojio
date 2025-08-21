//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Point;

typedef struct {
    double pitch, yaw, roll;
} Orientation;

typedef struct {
    Point position;
    Orientation orientation;
} Robot;

Robot robot;

void move(double distance, double angle) {
    double dx = distance * cos(angle);
    double dy = distance * sin(angle);
    robot.position.x += dx;
    robot.position.y += dy;
}

void rotate(double angle) {
    double c = cos(angle);
    double s = sin(angle);
    robot.orientation.pitch += angle;
    robot.orientation.yaw += angle;
    robot.orientation.roll += angle;
}

void set_position(double x, double y, double z) {
    robot.position.x = x;
    robot.position.y = y;
    robot.position.z = z;
}

void set_orientation(double pitch, double yaw, double roll) {
    robot.orientation.pitch = pitch;
    robot.orientation.yaw = yaw;
    robot.orientation.roll = roll;
}

void print_robot_info() {
    printf("Position: (%.2f, %.2f, %.2f)\n", robot.position.x, robot.position.y, robot.position.z);
    printf("Orientation: (%.2f, %.2f, %.2f)\n", robot.orientation.pitch, robot.orientation.yaw, robot.orientation.roll);
}

int main() {
    set_position(0, 0, 0);
    set_orientation(0, 0, 0);
    move(2, 90);
    rotate(180);
    move(1.5, 45);
    print_robot_info();
    return 0;
}