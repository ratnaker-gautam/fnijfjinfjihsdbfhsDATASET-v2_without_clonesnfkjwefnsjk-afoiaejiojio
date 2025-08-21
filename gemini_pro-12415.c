//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
    double speed;
    double heading;
} GPSData;

// Generate a random GPS data point
GPSData generateRandomGPSData() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random latitude between -90 and 90 degrees
    double latitude = (double) (rand() % 18000) / 100 - 90;

    // Generate a random longitude between -180 and 180 degrees
    double longitude = (double) (rand() % 36000) / 100 - 180;

    // Generate a random altitude between 0 and 10000 meters
    double altitude = (double) (rand() % 100000) / 10;

    // Generate a random speed between 0 and 100 kilometers per hour
    double speed = (double) (rand() % 10000) / 100;

    // Generate a random heading between 0 and 360 degrees
    double heading = (double) (rand() % 36000) / 100;

    // Return the generated GPS data
    return (GPSData) {latitude, longitude, altitude, speed, heading};
}

// Print the GPS data to the console
void printGPSData(GPSData data) {
    printf("Latitude: %.2f degrees\n", data.latitude);
    printf("Longitude: %.2f degrees\n", data.longitude);
    printf("Altitude: %.2f meters\n", data.altitude);
    printf("Speed: %.2f kilometers per hour\n", data.speed);
    printf("Heading: %.2f degrees\n", data.heading);
}

// Simulate the GPS navigation
void simulateGPSNavigation() {
    // Generate a random initial GPS data point
    GPSData initialData = generateRandomGPSData();

    // Print the initial GPS data
    printf("Initial GPS data:\n");
    printGPSData(initialData);

    // Simulate the movement of the GPS receiver
    for (int i = 0; i < 10; i++) {
        // Generate a random change in latitude, longitude, altitude, speed, and heading
        double latitudeChange = (double) (rand() % 1000) / 1000;
        double longitudeChange = (double) (rand() % 1000) / 1000;
        double altitudeChange = (double) (rand() % 1000) / 1000;
        double speedChange = (double) (rand() % 1000) / 1000;
        double headingChange = (double) (rand() % 1000) / 1000;

        // Update the GPS data
        initialData.latitude += latitudeChange;
        initialData.longitude += longitudeChange;
        initialData.altitude += altitudeChange;
        initialData.speed += speedChange;
        initialData.heading += headingChange;

        // Print the updated GPS data
        printf("\nUpdated GPS data:\n");
        printGPSData(initialData);
    }
}

// Main function
int main() {
    // Simulate the GPS navigation
    simulateGPSNavigation();

    return 0;
}