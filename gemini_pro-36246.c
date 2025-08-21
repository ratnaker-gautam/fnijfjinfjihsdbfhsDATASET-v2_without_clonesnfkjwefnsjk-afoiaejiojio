//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: curious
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
} GPSData;

// Generate a random GPS data point
GPSData generateGPSData() {
    GPSData data;
    data.latitude = (rand() % 180000) / 10000.0 - 90.0;
    data.longitude = (rand() % 360000) / 10000.0 - 180.0;
    data.altitude = (rand() % 10000) / 100.0;
    data.speed = (rand() % 100) / 10.0;
    data.heading = (rand() % 360);
    return data;
}

// Print the GPS data to the console
void printGPSData(GPSData data) {
    printf("Latitude: %.4f\n", data.latitude);
    printf("Longitude: %.4f\n", data.longitude);
    printf("Altitude: %.2f\n", data.altitude);
    printf("Speed: %.1f\n", data.speed);
    printf("Heading: %.0f\n", data.heading);
}

// Simulate GPS navigation
void simulateGPSNavigation() {
    // Initialize the GPS data
    GPSData data = generateGPSData();

    // Print the initial GPS data
    printf("Initial GPS data:\n");
    printGPSData(data);

    // Simulate movement
    for (int i = 0; i < 10; i++) {
        // Update the GPS data
        data = generateGPSData();

        // Print the updated GPS data
        printf("\nUpdated GPS data:\n");
        printGPSData(data);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate GPS navigation
    simulateGPSNavigation();

    return 0;
}