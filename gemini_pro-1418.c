//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: brave
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    double latitude;
    double longitude;
} coordinate;

typedef struct {
    coordinate currentPosition;
    coordinate destination;
    double speed;
    int heading;
} vehicle;

void printCoordinate(coordinate c) {
    printf("Latitude: %.6f, Longitude: %.6f\n", c.latitude, c.longitude);
}

void printVehicle(vehicle v) {
    printf("Current Position: ");
    printCoordinate(v.currentPosition);
    printf("Destination: ");
    printCoordinate(v.destination);
    printf("Speed: %.2f km/h  Heading: %d degrees\n", v.speed, v.heading);
}

void setVehicle(vehicle *v, coordinate currentPosition, coordinate destination, double speed, int heading) {
    v->currentPosition = currentPosition;
    v->destination = destination;
    v->speed = speed;
    v->heading = heading;
}

double distanceBetweenCoordinates(coordinate c1, coordinate c2) {
    double dLat = (c2.latitude - c1.latitude) * M_PI / 180.0;
    double dLon = (c2.longitude - c1.longitude) * M_PI / 180.0;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(c1.latitude * M_PI / 180.0) * cos(c2.latitude * M_PI / 180.0) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return 6371.0 * c;
}

int main() {
    // Initialize the vehicle
    vehicle v;
    setVehicle(&v, (coordinate) {37.7749, -122.4194}, (coordinate) {37.8025, -122.4061}, 60.0, 90);

    // Print the initial state of the vehicle
    printVehicle(v);

    // Simulate the vehicle's movement
    double time = 0.0;
    while (distanceBetweenCoordinates(v.currentPosition, v.destination) > 0.1) {
        // Update the vehicle's position
        v.currentPosition.latitude += v.speed * time * cos(v.heading * M_PI / 180.0) / 60.0 / 60.0;
        v.currentPosition.longitude += v.speed * time * sin(v.heading * M_PI / 180.0) / 60.0 / 60.0;

        // Update the time
        time += 0.1;

        // Print the current state of the vehicle
        printVehicle(v);
    }

    // Print the final state of the vehicle
    printVehicle(v);

    return 0;
}