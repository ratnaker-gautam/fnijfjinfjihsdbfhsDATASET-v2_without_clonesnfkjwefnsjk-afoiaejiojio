//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265

// Structure to represent a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GPSCoordinate;

// Function to calculate the distance between two GPS coordinates
double calculateDistance(GPSCoordinate coord1, GPSCoordinate coord2) {
    double lat1 = coord1.latitude * PI / 180;
    double lon1 = coord1.longitude * PI / 180;
    double lat2 = coord2.latitude * PI / 180;
    double lon2 = coord2.longitude * PI / 180;

    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    double radius = 6371; // Earth's radius in kilometers

    return radius * c;
}

// Function to simulate a GPS navigation system
void simulateGPSNavigation() {
    // Initialize the GPS coordinates of the starting point
    GPSCoordinate startCoord = {37.7833, -122.4167, 0};

    // Initialize the GPS coordinates of the destination
    GPSCoordinate destCoord = {37.4224, -122.0841, 0};

    // Calculate the distance between the starting point and the destination
    double distance = calculateDistance(startCoord, destCoord);

    // Print the distance to the destination
    printf("Distance to destination: %f kilometers\n", distance);

    // Simulate the journey by updating the GPS coordinates at regular intervals
    for (double i = 0; i <= distance; i += 0.1) {
        // Calculate the new GPS coordinates
        double lat = startCoord.latitude + (destCoord.latitude - startCoord.latitude) * i / distance;
        double lon = startCoord.longitude + (destCoord.longitude - startCoord.longitude) * i / distance;
        double alt = startCoord.altitude + (destCoord.altitude - startCoord.altitude) * i / distance;

        // Update the GPS coordinates
        startCoord.latitude = lat;
        startCoord.longitude = lon;
        startCoord.altitude = alt;

        // Print the current GPS coordinates
        printf("Current GPS coordinates: (%f, %f, %f)\n", startCoord.latitude, startCoord.longitude, startCoord.altitude);
    }

    // Print a message indicating that the destination has been reached
    printf("Destination reached!\n");
}

int main() {
    // Simulate the GPS navigation system
    simulateGPSNavigation();

    return 0;
}