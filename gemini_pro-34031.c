//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the GPS navigation system
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} GPS;

// Initialize the GPS navigation system
GPS gps = {
    .latitude = 0.0,
    .longitude = 0.0,
    .altitude = 0.0,
    .speed = 0.0,
    .heading = 0.0
};

// Simulate the GPS navigation system
void gps_update() {
    // Update the GPS position
    gps.latitude += (rand() % 10) / 100.0;
    gps.longitude += (rand() % 10) / 100.0;

    // Update the GPS altitude
    gps.altitude += (rand() % 10) / 100.0;

    // Update the GPS speed
    gps.speed += (rand() % 10) / 100.0;

    // Update the GPS heading
    gps.heading += (rand() % 10) / 100.0;
}

// Print the GPS navigation system data
void gps_print() {
    printf("Latitude:  %.2f\n", gps.latitude);
    printf("Longitude: %.2f\n", gps.longitude);
    printf("Altitude:  %.2f\n", gps.altitude);
    printf("Speed:     %.2f\n", gps.speed);
    printf("Heading:   %.2f\n", gps.heading);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate the GPS navigation system
    while (1) {
        gps_update();
        gps_print();
        sleep(1);
    }

    return 0;
}