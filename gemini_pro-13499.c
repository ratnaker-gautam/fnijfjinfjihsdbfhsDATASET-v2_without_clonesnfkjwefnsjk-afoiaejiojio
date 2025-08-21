//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare the type of the GPS coordinates
typedef struct {
    double latitude;
    double longitude;
} GPS_coordinates;

// Declare the function to simulate the GPS navigation
void GPS_navigation(GPS_coordinates *current_location, GPS_coordinates *destination) {
    // Calculate the distance between the current location and the destination
    double distance = sqrt(pow(destination->latitude - current_location->latitude, 2) + pow(destination->longitude - current_location->longitude, 2));

    // Simulate the GPS navigation by moving the current location towards the destination
    while (distance > 0.1) {
        // Calculate the direction from the current location to the destination
        double direction = atan2(destination->latitude - current_location->latitude, destination->longitude - current_location->longitude);

        // Move the current location in the direction of the destination
        current_location->latitude += 0.01 * cos(direction);
        current_location->longitude += 0.01 * sin(direction);

        // Calculate the new distance between the current location and the destination
        distance = sqrt(pow(destination->latitude - current_location->latitude, 2) + pow(destination->longitude - current_location->longitude, 2));
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the current location and destination
    GPS_coordinates current_location;
    GPS_coordinates destination;

    // Set the current location to a random location
    current_location.latitude = rand() / (double)RAND_MAX * 90 - 90;
    current_location.longitude = rand() / (double)RAND_MAX * 180 - 180;

    // Set the destination to a random location
    destination.latitude = rand() / (double)RAND_MAX * 90 - 90;
    destination.longitude = rand() / (double)RAND_MAX * 180 - 180;

    // Simulate the GPS navigation
    GPS_navigation(&current_location, &destination);

    // Print the final location
    printf("Final location: (%f, %f)\n", current_location.latitude, current_location.longitude);

    return 0;
}