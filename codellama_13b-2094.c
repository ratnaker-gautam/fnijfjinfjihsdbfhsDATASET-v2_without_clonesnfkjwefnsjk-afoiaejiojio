//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
/*
 * GPS Navigation Simulation Program
 *
 * This program simulates a GPS navigation system
 * and provides realistic results.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define M_PI 3.14159265358979323846

// Function to calculate distance between two points
double distance(double lat1, double lon1, double lat2, double lon2) {
    double R = 6371; // Earth radius in km
    double dLat = (lat2 - lat1) * M_PI / 180;
    double dLon = (lon2 - lon1) * M_PI / 180;
    double a = sin(dLat / 2) * sin(dLat / 2) +
              cos(lat1 * M_PI / 180) * cos(lat2 * M_PI / 180) *
              sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double d = R * c;
    return d;
}

// Function to calculate the bearing between two points
double bearing(double lat1, double lon1, double lat2, double lon2) {
    double dLon = (lon2 - lon1) * M_PI / 180;
    double y = sin(dLon) * cos(lat2 * M_PI / 180);
    double x = cos(lat1 * M_PI / 180) * sin(lat2 * M_PI / 180) -
              sin(lat1 * M_PI / 180) * cos(lat2 * M_PI / 180) * cos(dLon);
    double brng = atan2(y, x) * 180 / M_PI;
    return brng;
}

int main() {
    // Define starting point and destination coordinates
    double lat1 = 37.7749;
    double lon1 = -122.4194;
    double lat2 = 37.7779;
    double lon2 = -122.4188;

    // Calculate distance and bearing between points
    double dist = distance(lat1, lon1, lat2, lon2);
    double brng = bearing(lat1, lon1, lat2, lon2);

    // Print distance and bearing
    printf("Distance: %.2f km\n", dist);
    printf("Bearing: %.2f degrees\n", brng);

    return 0;
}