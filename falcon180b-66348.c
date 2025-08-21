//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of GPS coordinates
#define MAX_COORDINATES 100

// Define the structure for GPS coordinates
typedef struct {
    double latitude;
    double longitude;
    time_t timestamp;
} gps_coordinate;

int main() {
    int num_coordinates = 0;
    gps_coordinate coordinates[MAX_COORDINATES];

    // Initialize the random number generator
    srand(time(NULL));

    // Generate random GPS coordinates
    for (int i = 0; i < MAX_COORDINATES; i++) {
        // Generate a random latitude between -90 and 90 degrees
        double latitude = rand() % 180 - 90;

        // Generate a random longitude between -180 and 180 degrees
        double longitude = rand() % 360 - 180;

        // Set the timestamp to the current time
        time_t now = time(NULL);
        coordinates[i].timestamp = now;

        // Add the GPS coordinate to the array
        coordinates[i].latitude = latitude;
        coordinates[i].longitude = longitude;

        num_coordinates++;
    }

    // Print the GPS coordinates
    printf("Number of GPS coordinates: %d\n", num_coordinates);
    for (int i = 0; i < num_coordinates; i++) {
        printf("GPS coordinate %d:\n", i+1);
        printf("Latitude: %.2f\n", coordinates[i].latitude);
        printf("Longitude: %.2f\n", coordinates[i].longitude);
        printf("Timestamp: %s\n\n", ctime(&coordinates[i].timestamp));
    }

    return 0;
}