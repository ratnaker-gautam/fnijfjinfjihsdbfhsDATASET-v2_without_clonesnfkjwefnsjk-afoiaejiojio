//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265359
#define RADIUS 6371.0 // Earth's radius in kilometers
#define DEG_TO_RAD (PI/180)

// Define the structure of a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
} GPSCoordinate;

// Function to calculate the distance between two GPS coordinates
double calculateDistance(GPSCoordinate coord1, GPSCoordinate coord2) {
    double dLat = coord2.latitude - coord1.latitude;
    double dLon = coord2.longitude - coord1.longitude;
    double a = sin(dLat/2) * sin(dLat/2) + cos(DEG_TO_RAD*coord1.latitude) * cos(DEG_TO_RAD*coord2.latitude) * sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return RADIUS * c; // Return the distance in kilometers
}

// Function to get the current time in seconds since epoch
double getTime() {
    struct timespec ts;
    if (clock_gettime(CLOCK_REALTIME, &ts) == -1) {
        return -1;
    }
    return (double)ts.tv_sec + (double)ts.tv_nsec/1e9;
}

// Function to simulate GPS navigation
void simulateGPS(GPSCoordinate start, GPSCoordinate end, double speed, double timeStep) {
    double currentTime = getTime();
    double distance = calculateDistance(start, end);
    double timeToReach = distance/speed;
    double step = timeStep;
    while (currentTime < timeToReach) {
        currentTime += step;
        double progress = currentTime/timeToReach;
        double newLat = start.latitude + (end.latitude - start.latitude)*progress;
        double newLon = start.longitude + (end.longitude - start.longitude)*progress;
        printf("Current location: %.2f, %.2f\n", newLat, newLon);
        fflush(stdout);
        usleep(step*1e6);
    }
    printf("Reached destination!\n");
}

int main() {
    GPSCoordinate start = {37.7749, -122.4194}; // San Francisco
    GPSCoordinate end = {40.7128, -74.0060}; // New York
    double speed = 1000; // In kilometers per hour
    double timeStep = 1; // In seconds
    simulateGPS(start, end, speed, timeStep);
    return 0;
}