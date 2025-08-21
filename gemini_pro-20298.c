//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} gps_data_t;

// Define the GPS simulation function
void gps_simulate(gps_data_t *data) {
    // Update the GPS data
    data->latitude += (rand() % 100) / 10000.0;
    data->longitude += (rand() % 100) / 10000.0;
    data->altitude += (rand() % 100) / 1000.0;
    data->speed += (rand() % 10) / 100.0;
    data->heading += (rand() % 360) / 100.0;
}

// Define the main function
int main() {
    // Initialize the GPS data
    gps_data_t data;
    data.latitude = 0.0;
    data.longitude = 0.0;
    data.altitude = 0.0;
    data.speed = 0.0;
    data.heading = 0.0;

    // Seed the random number generator
    srand(time(NULL));

    // Simulate the GPS data
    for (int i = 0; i < 100; i++) {
        gps_simulate(&data);

        // Print the GPS data
        printf("Latitude: %.5f\n", data.latitude);
        printf("Longitude: %.5f\n", data.longitude);
        printf("Altitude: %.2f\n", data.altitude);
        printf("Speed: %.2f\n", data.speed);
        printf("Heading: %.2f\n\n", data.heading);
    }

    return 0;
}