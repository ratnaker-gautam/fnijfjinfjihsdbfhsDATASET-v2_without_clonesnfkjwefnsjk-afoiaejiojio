//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

// Define the GPS navigation structure
typedef struct GPSNavigation {
    int x;
    int y;
    int z;
    double lat;
    double lng;
    double bearing;
    double distance;
} GPSNavigation;

// Function to calculate the distance between two points
double distance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to calculate the bearing between two points
double bearing(int x1, int y1, int x2, int y2) {
    double angle = atan2(y2 - y1, x2 - x1) * 180 / PI;
    if (angle < 0) {
        angle += 360;
    }
    return angle;
}

// Main function
int main() {
    // Create a GPS navigation structure
    GPSNavigation navigation;

    // Initialize the GPS navigation structure
    navigation.x = 10;
    navigation.y = 20;
    navigation.z = 30;
    navigation.lat = 37.73323;
    navigation.lng = -122.41941;
    navigation.bearing = 120;
    navigation.distance = 100;

    // Print the GPS navigation structure
    printf("x: %d\n", navigation.x);
    printf("y: %d\n", navigation.y);
    printf("z: %d\n", navigation.z);
    printf("lat: %.6f\n", navigation.lat);
    printf("lng: %.6f\n", navigation.lng);
    printf("bearing: %.2f\n", navigation.bearing);
    printf("distance: %.2f\n", navigation.distance);

    return 0;
}