//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector3D;

typedef struct {
    double pitch, roll, yaw;
} EulerAngles;

void init_random_seed() {
    srand(time(NULL));
}

double rand_double(double min, double max) {
    return (rand() % 1000) * (max - min) / 1000.0 + min;
}

Vector3D rand_vector3d(double min_x, double max_x, double min_y, double max_y, double min_z, double max_z) {
    Vector3D v;
    v.x = rand_double(min_x, max_x);
    v.y = rand_double(min_y, max_y);
    v.z = rand_double(min_z, max_z);
    return v;
}

EulerAngles rand_euler_angles(double min_pitch, double max_pitch, double min_roll, double max_roll, double min_yaw, double max_yaw) {
    EulerAngles e;
    e.pitch = rand_double(min_pitch, max_pitch);
    e.roll = rand_double(min_roll, max_roll);
    e.yaw = rand_double(min_yaw, max_yaw);
    return e;
}

void print_vector3d(Vector3D v) {
    printf("(%f, %f, %f)\n", v.x, v.y, v.z);
}

void print_euler_angles(EulerAngles e) {
    printf("(%.2f, %.2f, %.2f)\n", e.pitch, e.roll, e.yaw);
}

int main() {
    init_random_seed();

    Vector3D v1 = rand_vector3d(-10.0, 10.0, -10.0, 10.0, -10.0, 10.0);
    Vector3D v2 = rand_vector3d(-10.0, 10.0, -10.0, 10.0, -10.0, 10.0);

    double distance = sqrt(pow(v2.x - v1.x, 2) + pow(v2.y - v1.y, 2) + pow(v2.z - v1.z, 2));

    printf("Distance between two random 3D vectors: %.2f\n", distance);

    EulerAngles e1 = rand_euler_angles(-180.0, 180.0, -90.0, 90.0, -180.0, 180.0);
    EulerAngles e2 = rand_euler_angles(-180.0, 180.0, -90.0, 90.0, -180.0, 180.0);

    double dot_product = e1.pitch * e2.pitch + e1.roll * e2.roll + e1.yaw * e2.yaw;

    printf("Dot product of two random Euler angles: %.2f\n", dot_product);

    return 0;
}