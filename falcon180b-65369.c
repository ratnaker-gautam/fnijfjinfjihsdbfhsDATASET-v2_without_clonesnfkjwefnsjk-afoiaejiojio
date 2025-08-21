//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846

// Define the structure for GPS data
typedef struct {
    double latitude;
    double longitude;
    double speed;
    int direction;
} GPSData;

// Function to initialize GPS data
void initGPSData(GPSData *gpsData) {
    gpsData->latitude = 0.0;
    gpsData->longitude = 0.0;
    gpsData->speed = 0.0;
    gpsData->direction = 0;
}

// Function to update GPS data
void updateGPSData(GPSData *gpsData, double deltaLatitude, double deltaLongitude, double deltaTime) {
    gpsData->latitude += deltaLatitude;
    gpsData->longitude += deltaLongitude;
    gpsData->speed = (2.0 * PI * 6378137.0) / (2.0 * PI * 6378137.0 * cos(gpsData->latitude)) * deltaTime;
    gpsData->direction = (int)round(gpsData->direction + ((gpsData->speed * deltaTime) / 6378137.0) * sin(gpsData->latitude));
}

// Function to print GPS data
void printGPSData(GPSData *gpsData) {
    printf("Latitude: %.6f\n", gpsData->latitude);
    printf("Longitude: %.6f\n", gpsData->longitude);
    printf("Speed: %.2f m/s\n", gpsData->speed);
    printf("Direction: %d degrees\n", gpsData->direction);
}

// Function to simulate GPS data
void simulateGPS(double startLatitude, double startLongitude, double endLatitude, double endLongitude, double deltaTime, int numSteps) {
    GPSData gpsData;
    initGPSData(&gpsData);

    double deltaLatitude = (endLatitude - startLatitude) / numSteps;
    double deltaLongitude = (endLongitude - startLongitude) / numSteps;

    for (int i = 0; i < numSteps; i++) {
        updateGPSData(&gpsData, deltaLatitude, deltaLongitude, deltaTime);
        printGPSData(&gpsData);
    }
}

int main() {
    double startLatitude = 37.774929;
    double startLongitude = -122.419416;
    double endLatitude = 40.712776;
    double endLongitude = -74.005974;
    double deltaTime = 0.1;
    int numSteps = 100;

    simulateGPS(startLatitude, startLongitude, endLatitude, endLongitude, deltaTime, numSteps);

    return 0;
}