//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the GPS data struct
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} gps_data;

// Define the GPS simulation function
void gps_simulate(gps_data *data) {
    // Update the GPS data
    data->latitude += 0.0001 * cos(data->heading * M_PI / 180);
    data->longitude += 0.0001 * sin(data->heading * M_PI / 180);
    data->altitude += 0.0001;
    data->speed = sqrt(pow(data->latitude, 2) + pow(data->longitude, 2) + pow(data->altitude, 2));
    data->heading = atan2(data->longitude, data->latitude) * 180 / M_PI;
}

// Define the main function
int main() {
    // Create a GPS data struct
    gps_data data;

    // Initialize the GPS data
    data.latitude = 0.0;
    data.longitude = 0.0;
    data.altitude = 0.0;
    data.speed = 0.0;
    data.heading = 0.0;

    // Simulate the GPS data
    for (int i = 0; i < 1000; i++) {
        gps_simulate(&data);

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