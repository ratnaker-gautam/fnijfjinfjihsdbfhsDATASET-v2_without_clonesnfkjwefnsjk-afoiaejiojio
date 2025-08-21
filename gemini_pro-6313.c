//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000.0

// Define the GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GPSData;

// Define the function to calculate the distance between two GPS points
double calculateDistance(GPSData point1, GPSData point2) {
    // Convert the latitudes and longitudes to radians
    double lat1 = point1.latitude * M_PI / 180.0;
    double lon1 = point1.longitude * M_PI / 180.0;
    double lat2 = point2.latitude * M_PI / 180.0;
    double lon2 = point2.longitude * M_PI / 180.0;

    // Calculate the difference in latitudes and longitudes
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    // Calculate the distance using the Haversine formula
    double a = pow(sin(dLat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dLon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

// Define the function to simulate GPS navigation
void simulateNavigation() {
    // Create an array of GPS data points
    GPSData points[] = {
        {40.7127, -74.0059, 0.0},
        {40.7128, -74.0058, 0.0},
        {40.7129, -74.0057, 0.0},
        {40.7130, -74.0056, 0.0},
        {40.7131, -74.0055, 0.0},
        {40.7132, -74.0054, 0.0},
        {40.7133, -74.0053, 0.0},
        {40.7134, -74.0052, 0.0},
        {40.7135, -74.0051, 0.0},
        {40.7136, -74.0050, 0.0}
    };

    // Calculate the total distance traveled
    double totalDistance = 0.0;
    for (int i = 0; i < sizeof(points) / sizeof(points[0]) - 1; i++) {
        totalDistance += calculateDistance(points[i], points[i + 1]);
    }

    // Print the total distance traveled
    printf("Total distance traveled: %f meters\n", totalDistance);
}

// Define the main function
int main() {
    // Simulate GPS navigation
    simulateNavigation();

    return 0;
}