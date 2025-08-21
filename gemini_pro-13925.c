//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
} Coordinate;

Coordinate calculate_next_coordinate(Coordinate current_coordinate, double speed, double bearing) {
    Coordinate next_coordinate;

    double distance = speed / 3600; // Convert speed from km/h to km/s
    double bearing_radians = bearing * PI / 180; // Convert bearing from degrees to radians

    next_coordinate.latitude = current_coordinate.latitude + distance * cos(bearing_radians);
    next_coordinate.longitude = current_coordinate.longitude + distance * sin(bearing_radians);

    return next_coordinate;
}

int main() {
    // Initialize the starting coordinates
    Coordinate current_coordinate = {0, 0};

    // Initialize the speed and bearing
    double speed = 100; // km/h
    double bearing = 0; // degrees

    // Simulate the GPS navigation
    while (1) {
        // Calculate the next coordinate
        Coordinate next_coordinate = calculate_next_coordinate(current_coordinate, speed, bearing);

        // Update the current coordinate
        current_coordinate = next_coordinate;

        // Print the current coordinate
        printf("Latitude: %.6f, Longitude: %.6f\n", current_coordinate.latitude, current_coordinate.longitude);

        // Check if the user wants to change the speed or bearing
        char input[1024];
        printf("Enter 's' to change speed, 'b' to change bearing, or 'q' to quit: ");
        scanf("%s", input);

        if (strcmp(input, "s") == 0) {
            printf("Enter the new speed (km/h): ");
            scanf("%lf", &speed);
        } else if (strcmp(input, "b") == 0) {
            printf("Enter the new bearing (degrees): ");
            scanf("%lf", &bearing);
        } else if (strcmp(input, "q") == 0) {
            break;
        }
    }

    return 0;
}