//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

// Define the GPS data structure
typedef struct GPSData {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} GPSData;

// Define the GPS simulator function
void GPSSimulator(GPSData *data, double latitude, double longitude, double altitude, double speed, double heading) {
    // Update the GPS data
    data->latitude = latitude;
    data->longitude = longitude;
    data->altitude = altitude;
    data->speed = speed;
    data->heading = heading;
}

// Define the main function
int main() {
    // Create a GPS data structure
    GPSData data;

    // Initialize the GPS data
    GPSSimulator(&data, 37.422033, 122.084944, 0.0, 0.0, 0.0);

    // Print the GPS data
    printf("Latitude: %f\n", data.latitude);
    printf("Longitude: %f\n", data.longitude);
    printf("Altitude: %f\n", data.altitude);
    printf("Speed: %f\n", data.speed);
    printf("Heading: %f\n", data.heading);

    // Simulate the GPS data
    for (int i = 0; i < 100; i++) {
        // Update the GPS data
        GPSSimulator(&data, data.latitude + (rand() % 100) / 10000.0, data.longitude + (rand() % 100) / 10000.0, data.altitude + (rand() % 100) / 1000.0, data.speed + (rand() % 100) / 100.0, data.heading + (rand() % 100) / 100.0);

        // Print the GPS data
        printf("Latitude: %f\n", data.latitude);
        printf("Longitude: %f\n", data.longitude);
        printf("Altitude: %f\n", data.altitude);
        printf("Speed: %f\n", data.speed);
        printf("Heading: %f\n", data.heading);
    }

    return 0;
}