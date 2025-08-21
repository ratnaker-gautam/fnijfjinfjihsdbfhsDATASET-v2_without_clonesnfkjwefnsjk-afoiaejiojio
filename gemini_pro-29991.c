//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Linus Torvalds style GPS navigation simulation

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} gps_data_t;

// Define the GPS simulator function
void gps_simulator(gps_data_t *gps_data) {
    // Simulate the GPS data by updating the position, speed, and heading
    gps_data->latitude += 0.001;
    gps_data->longitude += 0.001;
    gps_data->altitude += 1.0;
    gps_data->speed += 1.0;
    gps_data->heading += 1.0;
}

// Define the main function
int main(int argc, char *argv[]) {
    // Create a GPS data object
    gps_data_t gps_data;

    // Initialize the GPS data
    gps_data.latitude = 0.0;
    gps_data.longitude = 0.0;
    gps_data.altitude = 0.0;
    gps_data.speed = 0.0;
    gps_data.heading = 0.0;

    // Simulate the GPS data for 10 seconds
    for (int i = 0; i < 10; i++) {
        gps_simulator(&gps_data);

        // Print the GPS data to the console
        printf("Latitude: %f\n", gps_data.latitude);
        printf("Longitude: %f\n", gps_data.longitude);
        printf("Altitude: %f\n", gps_data.altitude);
        printf("Speed: %f\n", gps_data.speed);
        printf("Heading: %f\n", gps_data.heading);
        printf("\n");
    }

    return 0;
}