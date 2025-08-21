//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the GPS navigation simulation structure
typedef struct GPS_NAV_SIM {
    double lat;
    double lng;
    double speed;
    double direction;
    double time;
} GPS_NAV_SIM;

// Function to simulate GPS navigation
void simulate_gps_nav(GPS_NAV_SIM *gps_nav) {
    // Update the time
    gps_nav->time = time(NULL);

    // Simulate random noise
    gps_nav->lat += (rand() % 10) / 1000.0;
    gps_nav->lng += (rand() % 10) / 1000.0;

    // Calculate the new direction
    gps_nav->direction = atan2(gps_nav->lat, gps_nav->lng) * 180.0 / M_PI;

    // Update the speed
    gps_nav->speed = rand() % 20 + 5;
}

int main() {
    // Create a GPS navigation simulation structure
    GPS_NAV_SIM gps_nav;

    // Initialize the GPS navigation simulation structure
    gps_nav.lat = 37.733333;
    gps_nav.lng = -122.416667;
    gps_nav.speed = 10.0;
    gps_nav.direction = 90.0;
    gps_nav.time = time(NULL);

    // Simulate GPS navigation
    simulate_gps_nav(&gps_nav);

    // Print the GPS navigation simulation structure
    printf("Lat: %.6f\n", gps_nav.lat);
    printf("Lng: %.6f\n", gps_nav.lng);
    printf("Speed: %.2f\n", gps_nav.speed);
    printf("Direction: %.2f\n", gps_nav.direction);
    printf("Time: %.2f\n", gps_nav.time);

    return 0;
}