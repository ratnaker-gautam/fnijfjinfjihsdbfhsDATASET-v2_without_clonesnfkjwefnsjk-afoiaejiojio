//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define DEG2RAD(x) ((x) * M_PI / 180.0)

typedef struct GPSData {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
    double timestamp;
} GPSData;

GPSData generateGPSData(double latitude, double longitude, double altitude, double speed, double heading, double timestamp) {
    GPSData data;
    data.latitude = latitude;
    data.longitude = longitude;
    data.altitude = altitude;
    data.speed = speed;
    data.heading = heading;
    data.timestamp = timestamp;
    return data;
}

void printGPSData(GPSData data) {
    printf("Latitude: %.6f\n", data.latitude);
    printf("Longitude: %.6f\n", data.longitude);
    printf("Altitude: %.2f m\n", data.altitude);
    printf("Speed: %.2f km/h\n", data.speed);
    printf("Heading: %.2f degrees\n", data.heading);
    printf("Timestamp: %.0f\n", data.timestamp);
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Define GPS data parameters
    double latitude = 48.858093;
    double longitude = 2.294694;
    double altitude = 0.0;
    double speed = 0.0;
    double heading = 0.0;
    double timestamp = 0.0;

    // Generate GPS data
    GPSData data = generateGPSData(latitude, longitude, altitude, speed, heading, timestamp);

    // Print GPS data
    printGPSData(data);

    // Start GPS simulation
    while (1) {
        // Update GPS data
        latitude += (rand() % 100) / 100000.0;
        longitude += (rand() % 100) / 100000.0;
        altitude += (rand() % 100) / 10000.0;
        speed = (rand() % 100) / 10.0;
        heading = (rand() % 360) / 1.0;
        timestamp += 1.0;

        // Generate new GPS data
        data = generateGPSData(latitude, longitude, altitude, speed, heading, timestamp);

        // Print GPS data
        printGPSData(data);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}