//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector3D;

typedef struct {
    double roll, pitch, yaw;
} EulerAngles;

void init_drone() {
    printf("Initializing drone...\n");
    printf("Drone initialized!\n");
}

void move_drone(double dx, double dy, double dz) {
    printf("Moving drone %.2f meters forward...\n", dx);
}

void rotate_drone(double dr, double dp, double dy) {
    printf("Rotating drone %.2f degrees around x-axis...\n", dr);
    printf("Rotating drone %.2f degrees around y-axis...\n", dp);
    printf("Rotating drone %.2f degrees around z-axis...\n", dy);
}

void takeoff_drone() {
    printf("Taking off...\n");
    printf("Drone is now flying at an altitude of 10 meters!\n");
}

void land_drone() {
    printf("Landing drone...\n");
    printf("Drone has safely landed.\n");
}

int main() {
    init_drone();
    move_drone(5.0, 0.0, 0.0);
    rotate_drone(45.0, 0.0, 0.0);
    takeoff_drone();
    move_drone(0.0, 10.0, 0.0);
    rotate_drone(0.0, 90.0, 0.0);
    move_drone(10.0, 0.0, 0.0);
    rotate_drone(0.0, 0.0, 90.0);
    land_drone();
    return 0;
}