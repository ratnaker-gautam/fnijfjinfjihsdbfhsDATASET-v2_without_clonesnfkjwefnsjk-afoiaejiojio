//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: brave
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define RADIANS_PER_DEGREE (M_PI / 180.0)

// GPS data structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GPSData;

// Earth's radius in meters
#define EARTH_RADIUS 6378137.0

// Calculate the distance between two GPS coordinates
double calculateDistance(GPSData point1, GPSData point2) {
    double dLat = (point2.latitude - point1.latitude) * RADIANS_PER_DEGREE;
    double dLon = (point2.longitude - point1.longitude) * RADIANS_PER_DEGREE;

    double a = sin(dLat / 2) * sin(dLat / 2) + cos(point1.latitude * RADIANS_PER_DEGREE) * cos(point2.latitude * RADIANS_PER_DEGREE) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c;
}

// Generate a random GPS coordinate within a given radius of a center point
GPSData generateRandomCoordinate(GPSData centerPoint, double radius) {
    double randomLatitude = centerPoint.latitude + (rand() / (double)RAND_MAX - 0.5) * radius * RADIANS_PER_DEGREE;
    double randomLongitude = centerPoint.longitude + (rand() / (double)RAND_MAX - 0.5) * radius * RADIANS_PER_DEGREE;

    return (GPSData) {randomLatitude, randomLongitude, centerPoint.altitude};
}

// Main function
int main() {
    // Set up the GPS simulation
    GPSData startingPoint = {37.7749, -122.4194, 0.0};
    double maxDistance = 1000.0; // Maximum distance from the starting point

    // Initialize the GPS data
    GPSData currentPosition;
    currentPosition.latitude = startingPoint.latitude;
    currentPosition.longitude = startingPoint.longitude;
    currentPosition.altitude = startingPoint.altitude;

    // GPS navigation loop
    while (1) {
        // Generate a random destination
        GPSData destination = generateRandomCoordinate(startingPoint, maxDistance);

        // Calculate the distance to the destination
        double distanceToDestination = calculateDistance(currentPosition, destination);
        
        printf("Distance to destination: %fm\n", distanceToDestination);
        printf("Destination latitude: %f\n", destination.latitude * RADIANS_PER_DEGREE);
        printf("Destination longitude: %f\n", destination.longitude * RADIANS_PER_DEGREE);
        
        double angle = -1.0;

        // Calculate the angle to the destination (in radians)
        if (destination.latitude != currentPosition.latitude) {
            angle = atan2(destination.latitude - currentPosition.latitude, destination.longitude - currentPosition.longitude);  
        }
        
        printf("Angle to destination: %f\n", angle);  
        
        // Navigate to the destination
        // Update the current position
        currentPosition.latitude = destination.latitude;
        currentPosition.longitude = destination.longitude;
        
        // Check if the destination has been reached
        if (distanceToDestination < 1.0) {
            printf("Destination reached!\n");
            break;
        }
    }

    return 0;
}