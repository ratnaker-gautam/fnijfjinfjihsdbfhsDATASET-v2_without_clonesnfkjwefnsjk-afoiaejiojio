//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double course;
} GPSData;

// Generate a random GPS data point
GPSData generateRandomGPSData() {
    GPSData data;
    data.latitude = (rand() % 180) - 90;
    data.longitude = (rand() % 360) - 180;
    data.altitude = rand() % 10000;
    data.speed = rand() % 100;
    data.course = rand() % 360;
    return data;
}

// Simulate GPS navigation
void simulateGPSNavigation() {
    // Initialize the GPS data
    GPSData data = generateRandomGPSData();

    // Print the initial GPS data
    printf("Initial GPS data:\n");
    printf("Latitude: %f\n", data.latitude);
    printf("Longitude: %f\n", data.longitude);
    printf("Altitude: %f\n", data.altitude);
    printf("Speed: %f\n", data.speed);
    printf("Course: %f\n", data.course);

    // Simulate GPS updates
    for (int i = 0; i < 10; i++) {
        // Generate a random GPS data point
        GPSData newData = generateRandomGPSData();

        // Update the GPS data
        data.latitude = newData.latitude;
        data.longitude = newData.longitude;
        data.altitude = newData.altitude;
        data.speed = newData.speed;
        data.course = newData.course;

        // Print the updated GPS data
        printf("\nUpdated GPS data:\n");
        printf("Latitude: %f\n", data.latitude);
        printf("Longitude: %f\n", data.longitude);
        printf("Altitude: %f\n", data.altitude);
        printf("Speed: %f\n", data.speed);
        printf("Course: %f\n", data.course);
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate GPS navigation
    simulateGPSNavigation();

    return 0;
}