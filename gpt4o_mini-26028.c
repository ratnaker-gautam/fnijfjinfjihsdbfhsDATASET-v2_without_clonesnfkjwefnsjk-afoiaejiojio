//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigator;

void initNavigator(GPSNavigator *navigator) {
    navigator->count = 0;
}

void addLocation(GPSNavigator *navigator, const char *name, double latitude, double longitude) {
    if (navigator->count < MAX_LOCATIONS) {
        strncpy(navigator->locations[navigator->count].name, name, MAX_NAME_LENGTH);
        navigator->locations[navigator->count].latitude = latitude;
        navigator->locations[navigator->count].longitude = longitude;
        navigator->count++;
    } else {
        printf("Location limit reached.\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371e3; // Earth's radius in meters
    double phi1 = lat1 * M_PI / 180;
    double phi2 = lat2 * M_PI / 180;
    double deltaPhi = (lat2 - lat1) * M_PI / 180;
    double deltaLambda = (lon2 - lon1) * M_PI / 180;

    double a = sin(deltaPhi / 2) * sin(deltaPhi / 2) + 
               cos(phi1) * cos(phi2) * 
               sin(deltaLambda / 2) * sin(deltaLambda / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c; // returns distance in meters
}

Location *findClosestLocation(GPSNavigator *navigator, double latitude, double longitude) {
    Location *closest = NULL;
    double minDistance = -1;

    for (int i = 0; i < navigator->count; i++) {
        double distance = calculateDistance(latitude, longitude, navigator->locations[i].latitude, navigator->locations[i].longitude);
        if (minDistance == -1 || distance < minDistance) {
            minDistance = distance;
            closest = &navigator->locations[i];
        }
    }

    return closest;
}

void displayRoute(const Location *start, const Location *destination) {
    printf("Starting at: %s (Lat: %.6f, Lon: %.6f)\n", start->name, start->latitude, start->longitude);
    printf("Destination: %s (Lat: %.6f, Lon: %.6f)\n", destination->name, destination->latitude, destination->longitude);
    printf("Calculating route...\n");
    printf("Estimated distance: %.2f meters\n", calculateDistance(start->latitude, start->longitude, destination->latitude, destination->longitude));
}

void simulateNavigation(GPSNavigator *navigator, double currentLatitude, double currentLongitude) {
    Location *closest = findClosestLocation(navigator, currentLatitude, currentLongitude);
    
    if (closest) {
        printf("Closest location is %s.\n", closest->name);
        displayRoute(&(navigator->locations[0]), closest); // Assuming starting point is the first location
    } else {
       printf("No locations found.\n");
    }
}

int main() {
    GPSNavigator navigator;
    initNavigator(&navigator);

    addLocation(&navigator, "Home", 37.7749, -122.4194);
    addLocation(&navigator, "Work", 37.7849, -122.4094);
    addLocation(&navigator, "Park", 37.7699, -122.4862);
    addLocation(&navigator, "Cafe", 37.7599, -122.4622);
    
    double currentLatitude = 37.7750; // Sample current location
    double currentLongitude = -122.4200;
    
    printf("Current GPS Location: (Lat: %.6f, Lon: %.6f)\n", currentLatitude, currentLongitude);
    simulateNavigation(&navigator, currentLatitude, currentLongitude);

    return 0;
}