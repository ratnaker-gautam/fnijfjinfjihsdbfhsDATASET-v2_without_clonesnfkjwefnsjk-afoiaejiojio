//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: inquisitive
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
    double latitude, longitude, altitude;
} GPSCoordinate;

void initDrone() {
    printf("Initializing drone...\n");
}

void takeoff() {
    printf("Taking off...\n");
}

void land() {
    printf("Landing...\n");
}

void move(double distance, double bearing) {
    printf("Moving %lf meters at bearing %lf degrees...\n", distance, bearing);
}

void rotate(double roll, double pitch, double yaw) {
    printf("Rotating: Roll=%lf, Pitch=%lf, Yaw=%lf\n", roll, pitch, yaw);
}

void setPosition(GPSCoordinate position) {
    printf("Setting position to: Latitude=%lf, Longitude=%lf, Altitude=%lf\n", position.latitude, position.longitude, position.altitude);
}

int main() {
    initDrone();
    takeoff();

    move(10.0, 45.0);
    rotate(0.0, 0.0, 90.0);
    move(20.0, 90.0);
    setPosition((GPSCoordinate) {37.7749, -122.4194, 0.0});
    land();

    return 0;
}