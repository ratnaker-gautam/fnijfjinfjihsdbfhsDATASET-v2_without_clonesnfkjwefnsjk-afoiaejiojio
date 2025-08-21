//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
} GPS_Coordinate;

// Function to calculate the distance between two GPS coordinates
double calculate_distance(GPS_Coordinate coord1, GPS_Coordinate coord2) {
    double earth_radius = 6371.0; // In kilometers

    double lat1 = coord1.latitude * M_PI / 180.0;
    double lon1 = coord1.longitude * M_PI / 180.0;
    double lat2 = coord2.latitude * M_PI / 180.0;
    double lon2 = coord2.longitude * M_PI / 180.0;

    double dlon = lon2 - lon1;
    double dlat = lat2 - lat1;

    double a = pow(sin(dlat / 2.0), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2.0), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return earth_radius * c;
}

// Function to simulate GPS navigation
void gps_navigation(GPS_Coordinate start, GPS_Coordinate end) {
    double total_distance = calculate_distance(start, end);
    double remaining_distance = total_distance;

    printf("Starting navigation from (%.6f, %.6f) to (%.6f, %.6f)\n", start.latitude, start.longitude, end.latitude, end.longitude);

    while (remaining_distance > 0.01) {
        // Calculate the next GPS coordinate along the path
        double step_distance = 0.1; // In kilometers
        double step_latitude = (end.latitude - start.latitude) * step_distance / total_distance;
        double step_longitude = (end.longitude - start.longitude) * step_distance / total_distance;

        GPS_Coordinate next_coordinate = {
            .latitude = start.latitude + step_latitude,
            .longitude = start.longitude + step_longitude
        };

        // Update the start coordinate and the remaining distance
        start = next_coordinate;
        remaining_distance -= step_distance;

        // Print the current GPS coordinate
        printf("Current GPS coordinate: (%.6f, %.6f)\n", start.latitude, start.longitude);
    }

    printf("Destination reached!\n");
}

int main() {
    // Define the starting and ending GPS coordinates
    GPS_Coordinate start = { 38.9072, -77.0369 };
    GPS_Coordinate end   = { 40.7128, -74.0059 };

    // Start GPS navigation
    gps_navigation(start, end);

    return 0;
}