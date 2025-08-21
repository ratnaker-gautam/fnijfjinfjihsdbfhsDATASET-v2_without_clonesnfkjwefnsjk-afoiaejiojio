//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    double lat;
    double lon;
    int time;
} Location;

Location current_location;
Location destination_location;

// Function to calculate distance between two locations
double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = pow(sin(dlat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return 6371 * c; // Earth's radius in kilometers
}

int main() {
    srand(time(NULL)); // Seed random number generator with current time

    current_location.lat = rand() % 90 + 1; // Generate random latitude between 1 and 90 degrees
    current_location.lon = rand() % 180 + 1; // Generate random longitude between 1 and 180 degrees
    current_location.time = 0;

    destination_location.lat = rand() % 90 + 1; // Generate random latitude between 1 and 90 degrees
    destination_location.lon = rand() % 180 + 1; // Generate random longitude between 1 and 180 degrees
    destination_location.time = 0;

    while (current_location.time < 10) { // Simulate GPS navigation for 10 minutes
        double distance = calculate_distance(current_location.lat, current_location.lon, destination_location.lat, destination_location.lon);
        printf("Current location: %.2f°N %.2f°E\n", current_location.lat, current_location.lon);
        printf("Destination: %.2f°N %.2f°E\n", destination_location.lat, destination_location.lon);
        printf("Distance: %.2f km\n", distance);
        printf("Time: %d minutes\n", current_location.time);
        printf("\n");

        current_location.lat += (destination_location.lat - current_location.lat) / 10;
        current_location.lon += (destination_location.lon - current_location.lon) / 10;
        current_location.time++;

        if (current_location.lat < 1 || current_location.lat > 90 || current_location.lon < 1 || current_location.lon > 180) { // Check if current location is out of bounds
            printf("Error: Current location is out of bounds.\n");
            break;
        }
    }

    return 0;
}