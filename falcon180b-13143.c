//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 9.81

typedef struct {
    double x, y, z;
} Vector3D;

typedef struct {
    double roll, pitch, yaw;
} EulerAngles;

void init() {
    printf("Initializing Drone Remote Control...\n");
}

void set_position(Vector3D* position) {
    printf("Setting position: (%lf, %lf, %lf)\n", position->x, position->y, position->z);
}

void set_orientation(EulerAngles* orientation) {
    printf("Setting orientation: (%lf, %lf, %lf)\n", orientation->roll, orientation->pitch, orientation->yaw);
}

void takeoff() {
    printf("Taking off...\n");
}

void land() {
    printf("Landing...\n");
}

void move_forward(double distance) {
    printf("Moving forward by %lf meters...\n", distance);
}

void move_backward(double distance) {
    printf("Moving backward by %lf meters...\n", distance);
}

void move_left(double distance) {
    printf("Moving left by %lf meters...\n", distance);
}

void move_right(double distance) {
    printf("Moving right by %lf meters...\n", distance);
}

void rotate_left(double angle) {
    printf("Rotating left by %lf degrees...\n", angle);
}

void rotate_right(double angle) {
    printf("Rotating right by %lf degrees...\n", angle);
}

int main() {
    init();

    Vector3D position = {0, 0, 0};
    set_position(&position);

    EulerAngles orientation = {0, 0, 0};
    set_orientation(&orientation);

    takeoff();

    move_forward(10);
    move_left(5);
    move_backward(3);
    move_right(2);

    rotate_left(45);
    rotate_right(90);

    land();

    return 0;
}