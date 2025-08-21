//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define EARTH_RADIUS 6371.01 // km

typedef struct {
    double lat;
    double lon;
} Coordinate;

double distance(Coordinate point1, Coordinate point2) {
    double lat1 = point1.lat * M_PI / 180.0;
    double lat2 = point2.lat * M_PI / 180.0;
    double dLat = (point2.lat - point1.lat) * M_PI / 180.0;
    double dLon = (point2.lon - point1.lon) * M_PI / 180.0;

    double a = sin(dLat / 2) * sin(dLat / 2) +
                cos(lat1) * cos(lat2) *
                sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

int main() {
    srand(time(NULL));

    // Initial coordinates
    Coordinate current = {37.7833, -122.4167};

    // Destination coordinates
    Coordinate destination = {37.8000, -122.4000};

    // Speed in km/h
    double speed = 50.0;

    // Time interval in seconds
    double dt = 1.0;

    // Simulation time in seconds
    double t = 0.0;

    // Main simulation loop
    while (distance(current, destination) > 0.1) {
        // Calculate the distance to the destination
        double distanceToDestination = distance(current, destination);

        // Calculate the time to reach the destination
        double timeToDestination = distanceToDestination / speed;

        // Calculate the current speed
        double currentSpeed = speed;

        // Update the current coordinates
        current.lat += currentSpeed * dt * cos(current.lat * M_PI / 180.0) * cos(current.lon * M_PI / 180.0);
        current.lon += currentSpeed * dt * cos(current.lat * M_PI / 180.0) * sin(current.lon * M_PI / 180.0);

        // Update the simulation time
        t += dt;

        // Print the current coordinates
        printf("%f, %f, %f, %f\n", t, current.lat, current.lon, distanceToDestination);
    }

    return 0;
}