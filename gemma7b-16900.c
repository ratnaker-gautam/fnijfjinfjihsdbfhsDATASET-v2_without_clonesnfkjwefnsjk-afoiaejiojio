//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the GPS navigation structure
typedef struct GPS_Navigation {
    double lat;
    double lng;
    double bearing;
    double distance;
} GPS_Navigation;

// Function to calculate the distance between two points
double calculate_distance(double lat1, double lng1, double lat2, double lng2) {
    double dx = lng2 - lng1;
    double dy = lat2 - lat1;
    double distance = sqrt(dx * dx + dy * dy) * 111.745;
    return distance;
}

// Function to calculate the bearing between two points
double calculate_bearing(double lat1, double lng1, double lat2, double lng2) {
    double dx = lng2 - lng1;
    double dy = lat2 - lat1;
    double bearing = atan2(dy, dx) * 180 / M_PI;
    return bearing;
}

// Main function
int main() {
    // Create a GPS navigation structure
    GPS_Navigation navigation;

    // Set the navigation structure values
    navigation.lat = 37.733233;
    navigation.lng = -122.419433;
    navigation.bearing = 32.1;
    navigation.distance = 10.0;

    // Print the navigation structure values
    printf("Latitude: %.6f\n", navigation.lat);
    printf("Longitude: %.6f\n", navigation.lng);
    printf("Bearing: %.2f degrees\n", navigation.bearing);
    printf("Distance: %.2f miles\n", navigation.distance);

    // Calculate the distance and bearing between two points
    double distance = calculate_distance(navigation.lat, navigation.lng, 37.733233, -122.419433);
    double bearing = calculate_bearing(navigation.lat, navigation.lng, 37.733233, -122.419433);

    // Print the calculated distance and bearing
    printf("Distance: %.2f miles\n", distance);
    printf("Bearing: %.2f degrees\n", bearing);

    return 0;
}