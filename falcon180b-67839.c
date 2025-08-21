//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point location;
    Point destination;
    int distance;
} GPS;

void initializeGPS(GPS *gps, Point location, Point destination) {
    gps->location = location;
    gps->destination = destination;
    gps->distance = 0;
}

void calculateDistance(GPS *gps) {
    int deltaX = gps->destination.x - gps->location.x;
    int deltaY = gps->destination.y - gps->location.y;
    gps->distance = sqrt(deltaX*deltaX + deltaY*deltaY);
}

void printGPSStatus(GPS gps) {
    printf("Current location: (%d, %d)\n", gps.location.x, gps.location.y);
    printf("Destination: (%d, %d)\n", gps.destination.x, gps.destination.y);
    printf("Distance: %d\n", gps.distance);
}

int main() {
    Point location = {0, 0};
    Point destination = {10, 20};
    GPS gps;

    initializeGPS(&gps, location, destination);
    calculateDistance(&gps);

    printf("GPS Simulation\n");
    while (gps.distance > 0) {
        printGPSStatus(gps);
        gps.location.x++;
        gps.location.y++;
        calculateDistance(&gps);
    }

    return 0;
}