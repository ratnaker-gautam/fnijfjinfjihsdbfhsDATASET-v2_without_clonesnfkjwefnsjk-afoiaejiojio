//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define a structure to represent a location
typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

// Define a function to calculate the distance between two points using the Haversine formula
double haversine(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Earth's radius in kilometers
    double dlat = (lat2 - lat1) * M_PI / 180.0;
    double dlon = (lon2 - lon1) * M_PI / 180.0;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c; // Distance in kilometers
}

// Function to display the current location
void displayLocation(Location loc) {
    printf("Current Location:\n");
    printf("Name: %s\n", loc.name);
    printf("Latitude: %.6f\n", loc.latitude);
    printf("Longitude: %.6f\n", loc.longitude);
}

// Function that simulates a GPS navigation system
void gpsNavigation(Location currentLoc, Location destination) {
    double distance = haversine(currentLoc.latitude, currentLoc.longitude, destination.latitude, destination.longitude);
    printf("\nCalculating route...\n");
    printf("Distance to %s: %.2f km\n", destination.name, distance);
    
    if (distance < 1.0) {
        printf("You have reached your destination!\n");
    } else {
        printf("You are %f km away from %s.\n", distance, destination.name);
        printf("Suggested actions:\n");
        printf("1. Continue straight for 500 meters\n");
        printf("2. Turn right at the next intersection\n");
    }
}

// Function to initialize a new location
Location createLocation(char *name, double latitude, double longitude) {
    Location loc;
    strcpy(loc.name, name);
    loc.latitude = latitude;
    loc.longitude = longitude;
    return loc;
}

// Main function
int main() {
    Location currentLocation = createLocation("Home", 40.7128, -74.0060); // Example coordinates for New York City
    Location destinationLocation;

    printf("Welcome to the GPS Navigation Simulator!\n");
    printf("You are currently at:\n");
    displayLocation(currentLocation);

    // Set destination
    destinationLocation = createLocation("Central Park", 40.7851, -73.9683); // Example coordinates for Central Park
    gpsNavigation(currentLocation, destinationLocation);

    // Interact with user for another destination
    char destName[50];
    double destLat, destLon;

    printf("\nEnter a new destination name: ");
    fgets(destName, sizeof(destName), stdin);
    destName[strcspn(destName, "\n")] = 0; // Remove newline character

    printf("Enter destination latitude: ");
    scanf("%lf", &destLat);
    printf("Enter destination longitude: ");
    scanf("%lf", &destLon);

    destinationLocation = createLocation(destName, destLat, destLon);
    gpsNavigation(currentLocation, destinationLocation);

    return 0;
}