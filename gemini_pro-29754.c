//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6378.137

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GPS_Coordinate;

GPS_Coordinate get_current_coordinates() {
    // Simulate GPS data by randomly generating coordinates within a certain range
    double latitude = 40.7127 + (rand() % 10000) / 10000.0;
    double longitude = -74.0059 + (rand() % 10000) / 10000.0;
    double altitude = 100.0 + (rand() % 1000) / 1000.0;

    GPS_Coordinate coordinates = {latitude, longitude, altitude};
    return coordinates;
}

double calculate_distance(GPS_Coordinate start, GPS_Coordinate end) {
    // Calculate the distance between two GPS coordinates using the Haversine formula
    double lat1 = start.latitude * PI / 180.0;
    double lat2 = end.latitude * PI / 180.0;
    double lon1 = start.longitude * PI / 180.0;
    double lon2 = end.longitude * PI / 180.0;

    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    double a = pow(sin(dLat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dLon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    double distance = EARTH_RADIUS * c;
    return distance;
}

int main() {
    // Initialize the starting and ending coordinates
    GPS_Coordinate start = {40.7127, -74.0059, 100.0};
    GPS_Coordinate end = {40.7047, -74.0123, 150.0};

    // Get the current GPS coordinates
    GPS_Coordinate current = get_current_coordinates();

    // Calculate the distance between the current coordinates and the starting point
    double distance_to_start = calculate_distance(current, start);

    // Calculate the distance between the current coordinates and the ending point
    double distance_to_end = calculate_distance(current, end);

    // Print the current GPS coordinates and the distances to the starting and ending points
    printf("Current GPS Coordinates:\n");
    printf("Latitude: %.6f\n", current.latitude);
    printf("Longitude: %.6f\n", current.longitude);
    printf("Altitude: %.2f\n\n", current.altitude);

    printf("Distance to Starting Point: %.2f km\n", distance_to_start);
    printf("Distance to Ending Point: %.2f km\n", distance_to_end);

    return 0;
}