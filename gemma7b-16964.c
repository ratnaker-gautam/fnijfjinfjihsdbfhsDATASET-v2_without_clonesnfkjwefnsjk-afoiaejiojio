//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

// Define the GPS navigation simulation structure
typedef struct GPS_NAV_SIM {
    double latitude;
    double longitude;
    double bearing;
    double distance;
} GPS_NAV_SIM;

// Function to calculate the distance between two points
double calculate_distance(double lat1, double lng1, double lat2, double lng2) {
    double dx = lng2 - lng1;
    double dy = lat2 - lat1;
    return sqrt(dx * dx + dy * dy) * 111.745;
}

// Function to calculate the bearing between two points
double calculate_bearing(double lat1, double lng1, double lat2, double lng2) {
    double dx = lng2 - lng1;
    double dy = lat2 - lat1;
    return atan2(dy, dx) * 180 / PI;
}

int main() {
    // Create a GPS navigation simulation structure
    GPS_NAV_SIM nav_sim;

    // Initialize the GPS navigation simulation structure
    nav_sim.latitude = 40.712804;
    nav_sim.longitude = -74.005974;
    nav_sim.bearing = 32.0;
    nav_sim.distance = 10.0;

    // Print the GPS navigation simulation structure
    printf("Latitude: %.6f\n", nav_sim.latitude);
    printf("Longitude: %.6f\n", nav_sim.longitude);
    printf("Bearing: %.2f degrees\n", nav_sim.bearing);
    printf("Distance: %.2f miles\n", nav_sim.distance);

    // Calculate the distance and bearing between the current location and the GPS navigation simulation structure
    double distance = calculate_distance(nav_sim.latitude, nav_sim.longitude, 41.0, -87.0);
    double bearing = calculate_bearing(nav_sim.latitude, nav_sim.longitude, 41.0, -87.0);

    // Print the distance and bearing
    printf("Distance: %.2f miles\n", distance);
    printf("Bearing: %.2f degrees\n", bearing);

    return 0;
}