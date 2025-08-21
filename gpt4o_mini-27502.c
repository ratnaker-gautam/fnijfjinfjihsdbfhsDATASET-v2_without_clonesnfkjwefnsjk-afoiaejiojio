//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50
#define PI 3.14159265

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int size;
} LocationList;

LocationList locationList;

void initializeLocations() {
    strncpy(locationList.locations[0].name, "Home", MAX_NAME_LENGTH);
    locationList.locations[0].latitude = 40.712776; // Example: New York City
    locationList.locations[0].longitude = -74.005974;

    strncpy(locationList.locations[1].name, "Office", MAX_NAME_LENGTH);
    locationList.locations[1].latitude = 40.706192; // Example: Lower Manhattan
    locationList.locations[1].longitude = -74.008978;

    strncpy(locationList.locations[2].name, "Central Park", MAX_NAME_LENGTH);
    locationList.locations[2].latitude = 40.785091; // Example: Central Park
    locationList.locations[2].longitude = -73.968285;

    strncpy(locationList.locations[3].name, "Statue of Liberty", MAX_NAME_LENGTH);
    locationList.locations[3].latitude = 40.689247; // Example: Statue of Liberty
    locationList.locations[3].longitude = -74.044502;

    locationList.size = 4;
}

double degreesToRadians(double degrees) {
    return degrees * (PI / 180);
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = degreesToRadians(lat2 - lat1);
    double dLon = degreesToRadians(lon2 - lon1);
    lat1 = degreesToRadians(lat1);
    lat2 = degreesToRadians(lat2);

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return 6371.0 * c; // Radius of earth in kilometers
}

void findNearestLocation(double userLat, double userLon) {
    double nearestDistance = -1;
    Location nearestLocation;

    for (int i = 0; i < locationList.size; i++) {
        double distance = calculateDistance(userLat, userLon,
                                            locationList.locations[i].latitude,
                                            locationList.locations[i].longitude);
        if (nearestDistance == -1 || distance < nearestDistance) {
            nearestDistance = distance;
            nearestLocation = locationList.locations[i];
        }
    }
    printf("The nearest location is: %s at a distance of %.2f km.\n",
           nearestLocation.name, nearestDistance);
}

void displayDirections(const char* start, const char* destination) {
    printf("Displaying directions from %s to %s:\n", start, destination);
    // Simulate directional instructions
    printf("1. Head towards the nearest main road.\n");
    printf("2. Take a left at the junction.\n");
    printf("3. Continue straight for 2 km.\n");
    printf("4. Your destination (%s) will be on your right.\n", destination);
}

int main() {
    initializeLocations();

    double userLat = 40.730610; // User's location example: Somewhere in NYC
    double userLon = -73.935242;

    findNearestLocation(userLat, userLon);

    char start[MAX_NAME_LENGTH];
    char destination[MAX_NAME_LENGTH];

    strncpy(start, "Home", MAX_NAME_LENGTH);
    strncpy(destination, "Office", MAX_NAME_LENGTH);

    displayDirections(start, destination);

    return 0;
}