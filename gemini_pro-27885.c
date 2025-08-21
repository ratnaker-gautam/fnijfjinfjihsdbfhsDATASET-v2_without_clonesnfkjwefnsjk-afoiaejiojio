//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// GPS receiver simulation
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} gps_data;

// Initialize GPS receiver simulation
void gps_init(gps_data *gps) {
    gps->latitude = 0.0;
    gps->longitude = 0.0;
    gps->altitude = 0.0;
    gps->speed = 0.0;
    gps->heading = 0.0;
}

// Update GPS receiver simulation
void gps_update(gps_data *gps, double dt) {
    // Update position
    gps->latitude += dt * gps->speed * cos(gps->heading);
    gps->longitude += dt * gps->speed * sin(gps->heading) / cos(gps->latitude);
    gps->altitude += dt * gps->speed * sin(gps->heading);
    
    // Update speed and heading
    gps->speed += dt * 0.1;
    gps->heading += dt * 0.01;
}

// Print GPS receiver simulation data
void gps_print(gps_data *gps) {
    printf("Latitude: %.6f\n", gps->latitude);
    printf("Longitude: %.6f\n", gps->longitude);
    printf("Altitude: %.2f\n", gps->altitude);
    printf("Speed: %.2f\n", gps->speed);
    printf("Heading: %.2f\n", gps->heading);
}

// Main function
int main() {
    // Initialize GPS receiver simulation
    gps_data gps;
    gps_init(&gps);

    // Update GPS receiver simulation for 10 seconds
    for (int i = 0; i < 100; i++) {
        gps_update(&gps, 0.1);
    }

    // Print GPS receiver simulation data
    gps_print(&gps);

    return 0;
}