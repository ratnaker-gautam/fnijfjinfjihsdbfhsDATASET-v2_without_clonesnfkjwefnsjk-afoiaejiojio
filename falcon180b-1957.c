//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double pitch, roll, yaw;
} EulerAngles;

typedef struct {
    double latitude, longitude, altitude;
} GPSCoordinates;

void initRandomSeed() {
    srand(time(NULL));
}

Vector randomVector() {
    Vector v;
    v.x = rand() % 100 - 50;
    v.y = rand() % 100 - 50;
    v.z = rand() % 100 - 50;
    return v;
}

EulerAngles randomEulerAngles() {
    EulerAngles e;
    e.pitch = rand() % 360;
    e.roll = rand() % 360;
    e.yaw = rand() % 360;
    return e;
}

GPSCoordinates randomGPSCoordinates() {
    GPSCoordinates g;
    g.latitude = rand() % 180 - 90;
    g.longitude = rand() % 360 - 180;
    g.altitude = rand() % 1000;
    return g;
}

void printVector(Vector v) {
    printf("%.2f, %.2f, %.2f\n", v.x, v.y, v.z);
}

void printEulerAngles(EulerAngles e) {
    printf("Pitch: %.2f, Roll: %.2f, Yaw: %.2f\n", e.pitch, e.roll, e.yaw);
}

void printGPSCoordinates(GPSCoordinates g) {
    printf("Latitude: %.2f, Longitude: %.2f, Altitude: %.2f\n", g.latitude, g.longitude, g.altitude);
}

int main() {
    initRandomSeed();

    Vector dronePosition = randomVector();
    EulerAngles droneOrientation = randomEulerAngles();
    GPSCoordinates gpsCoordinates = randomGPSCoordinates();

    printf("Drone position: ");
    printVector(dronePosition);
    printf("Drone orientation: ");
    printEulerAngles(droneOrientation);
    printf("GPS coordinates: ");
    printGPSCoordinates(gpsCoordinates);

    return 0;
}