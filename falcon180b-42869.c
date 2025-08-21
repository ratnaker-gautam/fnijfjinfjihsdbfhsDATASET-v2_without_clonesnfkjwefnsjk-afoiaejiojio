//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define G 9.81

typedef struct {
    double x, y, z;
} Vector3;

typedef struct {
    double roll, pitch, yaw;
} EulerAngles;

Vector3 gravity;

void init() {
    srand(time(NULL));
    gravity.x = 0;
    gravity.y = 0;
    gravity.z = -G;
}

void simulate(double dt) {
    double ax, ay, az, vx, vy, vz, r, p, y;
    vx = vy = vz = 0;
    r = sqrt(pow(vx, 2) + pow(vy, 2) + pow(vz, 2));
    p = atan2(vy, vx) * 180 / PI;
    y = atan2(sqrt(pow(vx, 2) + pow(vy, 2)), vz) * 180 / PI;
    ax = -gravity.x * cos(y) - gravity.y * sin(y);
    ay = -gravity.x * sin(y) - gravity.y * cos(y);
    az = -gravity.z;
    vx += ax * dt;
    vy += ay * dt;
    vz += az * dt;
}

void print_vector(Vector3 v) {
    printf("(%lf, %lf, %lf)\n", v.x, v.y, v.z);
}

void print_euler(EulerAngles e) {
    printf("(%lf, %lf, %lf)\n", e.roll, e.pitch, e.yaw);
}

int main() {
    init();
    Vector3 position = {0, 0, 0};
    Vector3 velocity = {0, 0, 0};
    EulerAngles orientation = {0, 0, 0};
    double dt = 0.01;

    while (1) {
        simulate(dt);
        position.x += velocity.x * dt;
        position.y += velocity.y * dt;
        position.z += velocity.z * dt;
        printf("Position: ");
        print_vector(position);
        printf("Velocity: ");
        print_vector(velocity);
        printf("Orientation: ");
        print_euler(orientation);
    }

    return 0;
}