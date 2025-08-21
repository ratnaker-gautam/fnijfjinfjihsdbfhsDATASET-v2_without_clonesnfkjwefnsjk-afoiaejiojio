//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Create a struct to represent a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
} GPS_Coordinate;

// Create a function to generate a random GPS coordinate
GPS_Coordinate generate_random_coordinate() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random latitude and longitude
    GPS_Coordinate coordinate;
    coordinate.latitude = (rand() / (RAND_MAX + 1.0)) * 180 - 90;
    coordinate.longitude = (rand() / (RAND_MAX + 1.0)) * 360 - 180;

    // Return the coordinate
    return coordinate;
}

// Create a function to simulate GPS navigation
void simulate_gps_navigation() {
    // Create a variable to store the current GPS coordinate
    GPS_Coordinate current_coordinate;

    // Generate a random starting coordinate
    current_coordinate = generate_random_coordinate();

    // Simulate driving for a random amount of time
    int duration = rand() % 600 + 120;
    for (int i = 0; i < duration; i++) {
        // Generate a random change in latitude and longitude
        double delta_latitude = (rand() / (RAND_MAX + 1.0)) * 0.01;
        double delta_longitude = (rand() / (RAND_MAX + 1.0)) * 0.01;

        // Update the current coordinate
        current_coordinate.latitude += delta_latitude;
        current_coordinate.longitude += delta_longitude;

        // Print the current coordinate
        printf("Current coordinate: (%f, %f)\n", current_coordinate.latitude, current_coordinate.longitude);
    }
}

// Main function
int main() {
    // Simulate GPS navigation
    simulate_gps_navigation();

    return 0;
}