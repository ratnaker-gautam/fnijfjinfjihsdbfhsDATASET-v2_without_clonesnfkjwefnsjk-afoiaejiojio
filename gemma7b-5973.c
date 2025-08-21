//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.1415926535

// Define GPS navigation structure
typedef struct GPS_NAV {
    double latitude;
    double longitude;
    double bearing;
    double distance;
} GPS_NAV;

// Function to calculate bearing
double calculate_bearing(double lat1, double lng1, double lat2, double lng2) {
    double dLon = lng2 - lng1;
    double dLat = lat2 - lat1;

    double bearing = atan2(dLat, dLon) * 180 / PI;

    return bearing;
}

// Function to calculate distance
double calculate_distance(double lat1, double lng1, double lat2, double lng2) {
    double R = 6371000; // Radius of the Earth in meters
    double dLat = lat2 - lat1;
    double dLng = lng2 - lng1;

    double distance = R * acos(sin(dLat / 2) * sin(dLng / 2) + cos(dLat / 2) * cos(dLng / 2) * sin(PI * dLat / 180) * sin(PI * dLng / 180)) * 2;

    return distance;
}

int main() {
    // Create a GPS navigation structure
    GPS_NAV nav;

    // Initialize the GPS navigation structure
    nav.latitude = 43.653238;
    nav.longitude = -79.383224;
    nav.bearing = 120;
    nav.distance = 10;

    // Calculate the bearing
    nav.bearing = calculate_bearing(nav.latitude, nav.longitude, 43.653243, -79.383221);

    // Calculate the distance
    nav.distance = calculate_distance(nav.latitude, nav.longitude, 43.653243, -79.383221);

    // Print the results
    printf("Latitude: %.6lf\n", nav.latitude);
    printf("Longitude: %.6lf\n", nav.longitude);
    printf("Bearing: %.2lf degrees\n", nav.bearing);
    printf("Distance: %.2lf miles\n", nav.distance);

    return 0;
}