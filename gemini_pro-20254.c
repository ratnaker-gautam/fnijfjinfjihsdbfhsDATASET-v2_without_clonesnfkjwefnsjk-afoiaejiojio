//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Structure to represent a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
} GPS_Coordinate;

// Function to calculate the distance between two GPS coordinates
double calculate_distance(GPS_Coordinate coord1, GPS_Coordinate coord2) {
    // Convert the coordinates to radians
    double lat1 = coord1.latitude * M_PI / 180;
    double lon1 = coord1.longitude * M_PI / 180;
    double lat2 = coord2.latitude * M_PI / 180;
    double lon2 = coord2.longitude * M_PI / 180;

    // Calculate the difference in latitudes and longitudes
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    // Calculate the distance using the Haversine formula
    double a = pow(sin(dLat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dLon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

// Function to simulate GPS navigation
void gps_navigation() {
    // Generate a random starting point
    srand(time(NULL));
    GPS_Coordinate starting_point;
    starting_point.latitude = rand() % 180 - 90;
    starting_point.longitude = rand() % 360 - 180;

    // Generate a random destination point
    GPS_Coordinate destination_point;
    destination_point.latitude = rand() % 180 - 90;
    destination_point.longitude = rand() % 360 - 180;

    // Calculate the distance between the starting point and the destination point
    double distance = calculate_distance(starting_point, destination_point);

    // Print the starting point, destination point, and distance
    printf("Starting point: %.2f, %.2f\n", starting_point.latitude, starting_point.longitude);
    printf("Destination point: %.2f, %.2f\n", destination_point.latitude, destination_point.longitude);
    printf("Distance: %.2f km\n", distance);
}

// Main function
int main() {
    // Simulate GPS navigation
    gps_navigation();

    return 0;
}