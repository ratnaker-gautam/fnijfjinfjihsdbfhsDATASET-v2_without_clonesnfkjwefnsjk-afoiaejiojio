//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} gps_data_t;

// Define the GPS simulator function
void gps_simulator(gps_data_t *data) {
    // Update the GPS data
    data->latitude += 0.0001;
    data->longitude += 0.0001;
    data->altitude += 1;
    data->speed = 10;
    data->heading = 0;
}

// Define the main function
int main() {
    // Create a GPS data structure
    gps_data_t data;

    // Initialize the GPS data
    data.latitude = 0;
    data.longitude = 0;
    data.altitude = 0;
    data.speed = 0;
    data.heading = 0;

    // Run the GPS simulator for 10 seconds
    for (int i = 0; i < 10; i++) {
        // Update the GPS data
        gps_simulator(&data);

        // Print the GPS data
        printf("Latitude: %f\n", data.latitude);
        printf("Longitude: %f\n", data.longitude);
        printf("Altitude: %f\n", data.altitude);
        printf("Speed: %f\n", data.speed);
        printf("Heading: %f\n", data.heading);
        printf("\n");
    }

    return 0;
}