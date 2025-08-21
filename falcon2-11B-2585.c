//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define RADIANS_PER_DEGREE (M_PI/180.0)
#define DEGREES_PER_RADIANS (180.0/M_PI)

// Function to convert degrees to radians
double degreesToRadians(double degrees) {
    return degrees * RADIANS_PER_DEGREE;
}

// Function to convert radians to degrees
double radiansToDegrees(double radians) {
    return radians * DEGREES_PER_RADIANS;
}

// Function to convert latitude and longitude to map coordinates
void convertLatLonToMap(double latitude, double longitude, int *x, int *y) {
    *x = floor(latitude * 1000000.0);
    *y = floor(longitude * 1000000.0);
}

// Function to convert map coordinates to latitude and longitude
void convertMapToLatLon(int x, int y, double *latitude, double *longitude) {
    *latitude = (x / 1000000.0) * DEGREES_PER_RADIANS;
    *longitude = (y / 1000000.0) * DEGREES_PER_RADIANS;
}

// Function to calculate distance between two points on a map
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double radius = 6371.0; // Earth's radius in km
    double dLat = radiansToDegrees(lat2 - lat1);
    double dLon = radiansToDegrees(lon2 - lon1);
    double a = sin(dLat / 2) * sin(dLat / 2) +
            cos(lat1 * DEGREES_PER_RADIANS) * cos(lat2 * DEGREES_PER_RADIANS) *
            sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return radius * c;
}

// Function to calculate bearing between two points on a map
double calculateBearing(double lat1, double lon1, double lat2, double lon2) {
    double dLat = radiansToDegrees(lat2 - lat1);
    double dLon = radiansToDegrees(lon2 - lon1);
    double bearing = atan2(sin(dLon) * cos(lat2 * DEGREES_PER_RADIANS),
                        cos(lat1 * DEGREES_PER_RADIANS) -
                        sin(lat1 * DEGREES_PER_RADIANS) *
                        sin(lat2 * DEGREES_PER_RADIANS) *
                        cos(dLat));
    if (bearing < 0) {
        bearing += 2 * M_PI;
    }
    return bearing * DEGREES_PER_RADIANS;
}

// Function to print the map coordinates of a point
void printMapCoordinates(int x, int y) {
    printf("Map coordinates: (%d, %d)\n", x, y);
}

// Function to print the latitude and longitude of a point
void printLatLon(double latitude, double longitude) {
    printf("Latitude: %.2f\n", latitude);
    printf("Longitude: %.2f\n", longitude);
}

// Main function
int main() {
    // Generate random latitude and longitude
    srand(time(NULL));
    double latitude = (rand() % 180) / 180.0 * M_PI;
    double longitude = (rand() % 360) / 180.0 * M_PI;

    // Convert latitude and longitude to map coordinates
    int x, y;
    convertLatLonToMap(latitude, longitude, &x, &y);

    // Print the map coordinates
    printf("Map coordinates: (%d, %d)\n", x, y);

    // Calculate distance and bearing between two points
    double distance, bearing;
    distance = calculateDistance(latitude, longitude, 50.12345, -1.23456);
    bearing = calculateBearing(latitude, longitude, 50.12345, -1.23456);

    // Print the distance and bearing
    printf("Distance: %.2f km\n", distance);
    printf("Bearing: %.2f degrees\n", bearing);

    // Convert map coordinates back to latitude and longitude
    double lat, lon;
    convertMapToLatLon(x, y, &lat, &lon);

    // Print the latitude and longitude
    printLatLon(lat, lon);

    return 0;
}