//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in kilometers
#define EARTH_RADIUS 6371

// Define the latitude and longitude of the starting point
#define START_LATITUDE 37.7749
#define START_LONGITUDE -122.4194

// Define the latitude and longitude of the destination point
#define DEST_LATITUDE 40.7128
#define DEST_LONGITUDE -74.0060

// Define the maximum number of iterations for the haversine formula
#define MAX_ITERATIONS 100

// Define the tolerance for the haversine formula
#define TOLERANCE 0.0001

// Define the output precision
#define OUTPUT_PRECISION 2

// Define the GPS coordinates struct
typedef struct {
    double latitude;
    double longitude;
} gps_coordinates_t;

// Define the haversine formula function
double haversine(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = pow(sin(dlat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c;
}

// Define the main function
int main() {
    // Initialize the GPS coordinates struct
    gps_coordinates_t start_gps;
    gps_coordinates_t dest_gps;

    // Set the latitude and longitude of the starting point
    start_gps.latitude = START_LATITUDE;
    start_gps.longitude = START_LONGITUDE;

    // Set the latitude and longitude of the destination point
    dest_gps.latitude = DEST_LATITUDE;
    dest_gps.longitude = DEST_LONGITUDE;

    // Calculate the distance between the starting and destination points using the haversine formula
    double distance = haversine(start_gps.latitude, start_gps.longitude, dest_gps.latitude, dest_gps.longitude);

    // Display the distance between the starting and destination points with output precision
    printf("The distance between the starting and destination points is: %.*f km\n", OUTPUT_PRECISION, distance);

    return 0;
}