//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the GPS navigation simulation structure
typedef struct GPS_NAV_SIM {
    double latitude;
    double longitude;
    double speed;
    double direction;
    int time;
} GPS_NAV_SIM;

// Create a GPS navigation simulation object
GPS_NAV_SIM nav_sim;

// Initialize the GPS navigation simulation object
void init_nav_sim() {
    nav_sim.latitude = 37.733233;
    nav_sim.longitude = -122.419433;
    nav_sim.speed = 20.0;
    nav_sim.direction = 30.0;
    nav_sim.time = 0;
}

// Update the GPS navigation simulation object
void update_nav_sim() {
    nav_sim.time++;
    nav_sim.latitude += nav_sim.speed * sin(nav_sim.direction) * 0.01 * nav_sim.time;
    nav_sim.longitude += nav_sim.speed * cos(nav_sim.direction) * 0.01 * nav_sim.time;
}

// Display the GPS navigation simulation object
void display_nav_sim() {
    printf("Latitude: %.6lf\n", nav_sim.latitude);
    printf("Longitude: %.6lf\n", nav_sim.longitude);
    printf("Speed: %.2lf km/h\n", nav_sim.speed);
    printf("Direction: %.2lf degrees\n", nav_sim.direction);
    printf("Time: %d seconds\n", nav_sim.time);
}

int main() {
    // Initialize the GPS navigation simulation object
    init_nav_sim();

    // Update the GPS navigation simulation object for 10 seconds
    for (int i = 0; i < 10; i++) {
        update_nav_sim();
    }

    // Display the GPS navigation simulation object
    display_nav_sim();

    return 0;
}