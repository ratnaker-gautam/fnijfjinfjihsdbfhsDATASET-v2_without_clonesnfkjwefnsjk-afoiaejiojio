//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DESTINATIONS 10
#define NAME_LEN 100

typedef struct {
    char name[NAME_LEN];
    double latitude;
    double longitude;
} Destination;

typedef struct {
    double currentLatitude;
    double currentLongitude;
    Destination destinations[MAX_DESTINATIONS];
    int destinationCount;
} GPS;

void initializeGPS(GPS *gps) {
    gps->currentLatitude = 0.0;
    gps->currentLongitude = 0.0;
    gps->destinationCount = 0;
}

void setCurrentLocation(GPS *gps, double latitude, double longitude) {
    gps->currentLatitude = latitude;
    gps->currentLongitude = longitude;
}

void addDestination(GPS *gps, const char *name, double latitude, double longitude) {
    if (gps->destinationCount < MAX_DESTINATIONS) {
        strcpy(gps->destinations[gps->destinationCount].name, name);
        gps->destinations[gps->destinationCount].latitude = latitude;
        gps->destinations[gps->destinationCount].longitude = longitude;
        gps->destinationCount++;
    } else {
        printf("Destination limit reached.\n");
    }
}

void displayDestinations(GPS *gps) {
    printf("Available Destinations:\n");
    for (int i = 0; i < gps->destinationCount; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1, gps->destinations[i].name,
               gps->destinations[i].latitude, gps->destinations[i].longitude);
    }
}

void navigateToDestination(GPS *gps, int index) {
    if (index < 0 || index >= gps->destinationCount) {
        printf("Invalid destination index.\n");
        return;
    }
    Destination destination = gps->destinations[index];
    printf("Navigating to: %s\n", destination.name);
    printf("Current Location: (Lat: %.6f, Lon: %.6f)\n", gps->currentLatitude, gps->currentLongitude);
    printf("Destination Location: (Lat: %.6f, Lon: %.6f)\n", destination.latitude, destination.longitude);
    
    // Simulate navigation instructions
    printf("Instructions:\n");
    printf("1. Head towards North-West to reach %.6f, %.6f\n", destination.latitude, destination.longitude);
}

int main() {
    GPS gps;
    initializeGPS(&gps);
    
    setCurrentLocation(&gps, 40.7128, -74.0060); // Setting current location to New York City

    addDestination(&gps, "Statue of Liberty", 40.6892, -74.0445);
    addDestination(&gps, "Central Park", 40.7851, -73.9683);
    addDestination(&gps, "Empire State Building", 40.748817, -73.985428);

    displayDestinations(&gps);

    int choice;
    printf("Select destination by number to navigate (1-%d): ", gps.destinationCount);
    scanf("%d", &choice);
    navigateToDestination(&gps, choice - 1);

    return 0;
}