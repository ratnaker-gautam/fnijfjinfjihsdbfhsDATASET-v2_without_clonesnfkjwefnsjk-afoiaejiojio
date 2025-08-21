//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the position of the GPS receiver
double lat = 37.7749;
double lon = -122.4194;

// Define the destination coordinates
double dest_lat = 40.7128;
double dest_lon = -74.0060;

// Define the speed of the vehicle in meters per second
double speed = 10.0;

// Define the time interval for each GPS update in seconds
double dt = 1.0;

// Define the tolerance for reaching the destination in meters
double tolerance = 10.0;

void gps_update() {
    // Simulate the GPS receiver update
    double d_lat = (rand() % 100) - 50;
    double d_lon = (rand() % 100) - 50;

    // Calculate the new position of the GPS receiver
    lat += d_lat;
    lon += d_lon;

    // Check if the GPS receiver has reached the destination
    double dist = sqrt(pow(lat - dest_lat, 2) + pow(lon - dest_lon, 2));
    if (dist < tolerance) {
        printf("Destination reached!\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));

    // Simulate the GPS navigation
    while (1) {
        // Calculate the distance between the GPS receiver and the destination
        double dist = sqrt(pow(lat - dest_lat, 2) + pow(lon - dest_lon, 2));

        // Calculate the time required to reach the destination at the current speed
        double t = dist / speed;

        // Simulate the GPS updates
        while (t > 0) {
            gps_update();
            t -= dt;
        }

        // Check if the GPS receiver has reached the destination
        if (dist < tolerance) {
            printf("Destination reached!\n");
            exit(0);
        }
    }

    return 0;
}