//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the GPS navigation simulation structure
typedef struct GPS_NAV_SIM {
    double lat;
    double lng;
    double speed;
    double direction;
    double time;
    double distance;
} GPS_NAV_SIM;

// Function to calculate the distance between two points
double distance(double lat1, double lng1, double lat2, double lng2) {
    double dx = lng2 - lng1;
    double dy = lat2 - lat1;
    return sqrt(dx * dx + dy * dy) * 111.132;
}

// Function to calculate the direction between two points
double direction(double lat1, double lng1, double lat2, double lng2) {
    double dx = lng2 - lng1;
    double dy = lat2 - lat1;
    return atan2(dy, dx) * 180.0 / M_PI;
}

// Main function
int main() {
    // Create a GPS navigation simulation structure
    GPS_NAV_SIM sim = {
        .lat = 37.733233,
        .lng = -122.419416,
        .speed = 20.0,
        .direction = 30.0,
        .time = 0.0,
        .distance = 0.0
    };

    // Calculate the distance and direction to the destination
    sim.distance = distance(sim.lat, sim.lng, 39.916818, -122.462222);
    sim.direction = direction(sim.lat, sim.lng, 39.916818, -122.462222);

    // Print the distance and direction
    printf("Distance: %.2f miles\n", sim.distance);
    printf("Direction: %.2f degrees\n", sim.direction);

    return 0;
}