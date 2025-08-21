//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371 // Radius in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} LocationList;

LocationList locationList;

// Function to add a location to the list
void addLocation(const char *name, double latitude, double longitude) {
    if (locationList.count < MAX_LOCATIONS) {
        strncpy(locationList.locations[locationList.count].name, name, 50);
        locationList.locations[locationList.count].latitude = latitude;
        locationList.locations[locationList.count].longitude = longitude;
        locationList.count++;
    } else {
        printf("Location list is full.\n");
    }
}

// Function to calculate distance between two locations using Haversine formula
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c; // Distance in kilometers
}

// Function to find the closest location to the current position
void findClosestLocation(double currentLat, double currentLon) {
    if (locationList.count == 0) {
        printf("No locations available.\n");
        return;
    }

    double minDistance = INFINITY;
    Location closestLocation;

    for (int i = 0; i < locationList.count; i++) {
        double distance = calculateDistance(currentLat, currentLon,
                                             locationList.locations[i].latitude,
                                             locationList.locations[i].longitude);
        if (distance < minDistance) {
            minDistance = distance;
            closestLocation = locationList.locations[i];
        }
    }

    printf("Closest location: %s (%.4f, %.4f) - Distance: %.2f km\n",
           closestLocation.name, closestLocation.latitude, closestLocation.longitude, minDistance);
}

// Function to display all locations
void displayLocations() {
    printf("Recorded Locations:\n");
    for (int i = 0; i < locationList.count; i++) {
        printf("%s: (%.4f, %.4f)\n", locationList.locations[i].name,
               locationList.locations[i].latitude, locationList.locations[i].longitude);
    }
}

int main() {
    // Initialize the location list
    locationList.count = 0;

    // Add some locations to the list
    addLocation("Location A", 40.7128, -74.0060); // New York
    addLocation("Location B", 34.0522, -118.2437); // Los Angeles
    addLocation("Location C", 51.5074, -0.1278); // London
    addLocation("Location D", 48.8566, 2.3522); // Paris
    addLocation("Location E", -33.4489, -70.6693); // Santiago

    // Display all recorded locations
    displayLocations();

    // User's current location (Example: Somewhere in the US)
    double currentLat = 39.7392; // Denver
    double currentLon = -104.9903;

    // Find and display the closest location
    findClosestLocation(currentLat, currentLon);

    return 0;
}