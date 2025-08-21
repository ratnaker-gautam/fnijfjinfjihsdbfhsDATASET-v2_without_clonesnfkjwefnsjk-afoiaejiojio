//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdint.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector3D;

typedef struct {
    double roll, pitch, yaw;
} EulerAngles;

typedef struct {
    double latitude, longitude;
} GPSCoordinate;

typedef struct {
    Vector3D position;
    EulerAngles orientation;
    GPSCoordinate gps;
} DroneState;

DroneState drone;

void initDrone() {
    drone.position.x = 0;
    drone.position.y = 0;
    drone.position.z = 0;
    drone.orientation.roll = 0;
    drone.orientation.pitch = 0;
    drone.orientation.yaw = 0;
    drone.gps.latitude = 0;
    drone.gps.longitude = 0;
}

void moveDrone(double distance, double heading) {
    double cosHeading = cos(heading);
    double sinHeading = sin(heading);
    drone.position.x += distance * cosHeading;
    drone.position.y += distance * sinHeading;
}

void rotateDrone(double roll, double pitch, double yaw) {
    drone.orientation.roll += roll;
    drone.orientation.pitch += pitch;
    drone.orientation.yaw += yaw;
}

void updateGPS(double latitude, double longitude) {
    drone.gps.latitude = latitude;
    drone.gps.longitude = longitude;
}

void printDroneState() {
    printf("Position: (%.2f, %.2f, %.2f)\n", drone.position.x, drone.position.y, drone.position.z);
    printf("Orientation: (%.2f, %.2f, %.2f)\n", drone.orientation.roll, drone.orientation.pitch, drone.orientation.yaw);
    printf("GPS: (%.4f, %.4f)\n", drone.gps.latitude, drone.gps.longitude);
}

int main() {
    initDrone();
    moveDrone(10, 0);
    rotateDrone(0, 0, 90);
    updateGPS(37.7749, -122.4194);
    printDroneState();
    return 0;
}