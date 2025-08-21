//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: intelligent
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

typedef struct {
    double latitude, longitude;
} GPSCoordinates;

void init() {
    printf("Initializing drone...\n");
    printf("Drone initialized successfully!\n");
}

void takeoff() {
    printf("Taking off...\n");
    printf("Drone has taken off successfully!\n");
}

void land() {
    printf("Landing...\n");
    printf("Drone has landed successfully!\n");
}

void move(double x, double y, double z) {
    printf("Moving drone to (%lf, %lf, %lf)...\n", x, y, z);
    printf("Drone has moved successfully!\n");
}

void rotate(double roll, double pitch, double yaw) {
    printf("Rotating drone by (%lf, %lf, %lf)...\n", roll, pitch, yaw);
    printf("Drone has rotated successfully!\n");
}

void gps(double latitude, double longitude) {
    printf("Setting GPS coordinates to (%lf, %lf)...\n", latitude, longitude);
    printf("GPS coordinates set successfully!\n");
}

int main() {
    init();
    takeoff();
    move(1.0, 2.0, 3.0);
    rotate(0.5, 0.7, 1.2);
    gps(37.774929, -122.419416);
    land();
    return 0;
}