//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Global variables
const double EARTH_RADIUS = 6371;
const double PI = 3.141592653589793;
const double GPS_ERROR = 10; // in meters

// Structure to represent a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
} GPSCoord;

// Function to calculate the distance between two GPS coordinates
double distanceBetweenCoords(GPSCoord c1, GPSCoord c2) {
    double lat1 = c1.latitude * PI / 180;
    double lat2 = c2.latitude * PI / 180;
    double lon1 = c1.longitude * PI / 180;
    double lon2 = c2.longitude * PI / 180;
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

// Function to generate a random GPS coordinate
GPSCoord generateRandomCoord() {
    GPSCoord coord;
    coord.latitude = (double)rand() / RAND_MAX * 180 - 90;
    coord.longitude = (double)rand() / RAND_MAX * 360 - 180;
    return coord;
}

// Function to simulate a GPS navigation
void simulateGPSNavigation(GPSCoord startCoord, GPSCoord endCoord) {
    GPSCoord currentCoord = startCoord;
    while (distanceBetweenCoords(currentCoord, endCoord) > GPS_ERROR) {
        currentCoord = generateRandomCoord();
        printf("Current location: (%.2f, %.2f)\n", currentCoord.latitude, currentCoord.longitude);
    }
    printf("Destination reached\n");
}

// Main function
int main() {
    srand(time(NULL));
    GPSCoord startCoord = {37.7749, -122.4194}; // San Francisco
    GPSCoord endCoord = {40.7127, -74.0059}; // New York
    simulateGPSNavigation(startCoord, endCoord);
    return 0;
}