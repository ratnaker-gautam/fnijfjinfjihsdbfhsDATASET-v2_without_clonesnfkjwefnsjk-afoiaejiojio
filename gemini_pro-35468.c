//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the coordinate system
typedef struct {
    double latitude;
    double longitude;
} Coordinate;

// Define the GPS data
typedef struct {
    Coordinate coordinate;
    double speed;
    double heading;
} GPSData;

// Create a GPS data structure
GPSData gpsData;

// Update the GPS data
void updateGPSData(double latitude, double longitude, double speed, double heading) {
    gpsData.coordinate.latitude = latitude;
    gpsData.coordinate.longitude = longitude;
    gpsData.speed = speed;
    gpsData.heading = heading;
}

// Calculate the distance between two coordinates
double calculateDistance(Coordinate coordinate1, Coordinate coordinate2) {
    // Convert the coordinates to radians
    double latitude1 = coordinate1.latitude * M_PI / 180;
    double longitude1 = coordinate1.longitude * M_PI / 180;
    double latitude2 = coordinate2.latitude * M_PI / 180;
    double longitude2 = coordinate2.longitude * M_PI / 180;

    // Calculate the difference in latitude and longitude
    double deltaLatitude = latitude2 - latitude1;
    double deltaLongitude = longitude2 - longitude1;

    // Calculate the distance using the Haversine formula
    double a = pow(sin(deltaLatitude / 2), 2) + cos(latitude1) * cos(latitude2) * pow(sin(deltaLongitude / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

// Calculate the bearing between two coordinates
double calculateBearing(Coordinate coordinate1, Coordinate coordinate2) {
    // Convert the coordinates to radians
    double latitude1 = coordinate1.latitude * M_PI / 180;
    double longitude1 = coordinate1.longitude * M_PI / 180;
    double latitude2 = coordinate2.latitude * M_PI / 180;
    double longitude2 = coordinate2.longitude * M_PI / 180;

    // Calculate the difference in latitude and longitude
    double deltaLatitude = latitude2 - latitude1;
    double deltaLongitude = longitude2 - longitude1;

    // Calculate the bearing using the atan2 function
    double bearing = atan2(deltaLongitude, deltaLatitude);

    // Convert the bearing to degrees
    bearing = bearing * 180 / M_PI;

    return bearing;
}

// Simulate the GPS navigation
void simulateGPSNavigation() {
    // Create a start coordinate
    Coordinate startCoordinate = {37.7749, -122.4194};

    // Create an end coordinate
    Coordinate endCoordinate = {37.7802, -122.4119};

    // Set the initial GPS data
    updateGPSData(startCoordinate.latitude, startCoordinate.longitude, 0, 0);

    // Simulate the navigation loop
    while (calculateDistance(gpsData.coordinate, endCoordinate) > 0.001) {
        // Calculate the bearing between the current position and the end coordinate
        double bearing = calculateBearing(gpsData.coordinate, endCoordinate);

        // Update the GPS data
        updateGPSData(gpsData.coordinate.latitude + 0.00001 * cos(bearing),
                      gpsData.coordinate.longitude + 0.00001 * sin(bearing),
                      0.00001,
                      bearing);

        // Print the GPS data
        printf("Latitude: %f, Longitude: %f, Speed: %f, Heading: %f\n",
               gpsData.coordinate.latitude, gpsData.coordinate.longitude,
               gpsData.speed, gpsData.heading);
    }
}

// Main function
int main() {
    // Simulate the GPS navigation
    simulateGPSNavigation();

    return 0;
}