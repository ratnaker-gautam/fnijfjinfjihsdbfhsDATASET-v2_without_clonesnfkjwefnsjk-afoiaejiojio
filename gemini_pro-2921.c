//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} Location;

typedef struct {
    double speed;
    double heading;
} Motion;

typedef struct {
    Location location;
    Motion motion;
} GPSData;

GPSData updateGPSData(GPSData data, double dt) {
    // Update the location based on the motion
    data.location.latitude += data.motion.speed * dt * cos(data.motion.heading * PI / 180) / 111111;
    data.location.longitude += data.motion.speed * dt * sin(data.motion.heading * PI / 180) / (111111 * cos(data.location.latitude * PI / 180));
    data.location.altitude += data.motion.speed * dt * sin(data.motion.heading * PI / 180);

    // Return the updated data
    return data;
}

void printGPSData(GPSData data) {
    // Print the GPS data
    printf("Latitude: %.6f\n", data.location.latitude);
    printf("Longitude: %.6f\n", data.location.longitude);
    printf("Altitude: %.2f\n", data.location.altitude);
    printf("Speed: %.2f\n", data.motion.speed);
    printf("Heading: %.2f\n", data.motion.heading);
}

int main() {
    // Initialize the GPS data
    GPSData data = {
        .location = {
            .latitude = 37.7749,
            .longitude = -122.4194,
            .altitude = 0
        },
        .motion = {
            .speed = 0,
            .heading = 0
        }
    };

    // Update the GPS data every second for 10 seconds
    for (double t = 0; t < 10; t++) {
        // Update the GPS data
        data = updateGPSData(data, 1);

        // Print the GPS data
        printGPSData(data);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}