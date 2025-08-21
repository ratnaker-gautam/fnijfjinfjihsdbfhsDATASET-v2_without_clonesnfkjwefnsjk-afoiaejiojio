//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WAYPOINTS 100

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Waypoint;

typedef struct {
    Waypoint waypoints[MAX_WAYPOINTS];
    int numWaypoints;
} GPSNavigator;

void initializeNavigator(GPSNavigator *navigator) {
    navigator->numWaypoints = 0;
}

void addWaypoint(GPSNavigator *navigator, const char *name, double latitude, double longitude) {
    if (navigator->numWaypoints < MAX_WAYPOINTS) {
        strcpy(navigator->waypoints[navigator->numWaypoints].name, name);
        navigator->waypoints[navigator->numWaypoints].latitude = latitude;
        navigator->waypoints[navigator->numWaypoints].longitude = longitude;
        navigator->numWaypoints++;
    } else {
        printf("Waypoint limit reached!\n");
    }
}

void printWaypoints(GPSNavigator *navigator) {
    printf("Waypoints:\n");
    for (int i = 0; i < navigator->numWaypoints; i++) {
        printf("%d: %s (%.6f, %.6f)\n", i + 1, navigator->waypoints[i].name,
               navigator->waypoints[i].latitude, navigator->waypoints[i].longitude);
    }
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Radius of the Earth in km
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;
    
    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return R * c; // Distance in km
}

int findNearestWaypoint(GPSNavigator *navigator, double currentLat, double currentLon) {
    int nearestIndex = -1;
    double minDistance = -1;

    for (int i = 0; i < navigator->numWaypoints; i++) {
        double distance = haversine(currentLat, currentLon,
                                     navigator->waypoints[i].latitude,
                                     navigator->waypoints[i].longitude);
        if (minDistance == -1 || distance < minDistance) {
            minDistance = distance;
            nearestIndex = i;
        }
    }
    return nearestIndex;
}

void navigateToNearestWaypoint(GPSNavigator *navigator, double currentLat, double currentLon) {
    int index = findNearestWaypoint(navigator, currentLat, currentLon);
    if (index != -1) {
        printf("Navigating to: %s (%.6f, %.6f)\n",
               navigator->waypoints[index].name,
               navigator->waypoints[index].latitude,
               navigator->waypoints[index].longitude);
    } else {
        printf("No waypoints available.\n");
    }
}

int main() {
    GPSNavigator navigator;
    initializeNavigator(&navigator);
    
    // Sample waypoints
    addWaypoint(&navigator, "Home", 40.748817, -73.985428); // New York
    addWaypoint(&navigator, "Office", 34.052235, -118.243683); // Los Angeles
    addWaypoint(&navigator, "Park", 51.507351, -0.127758); // London
    addWaypoint(&navigator, "Beach", -33.867850, 151.207320); // Sydney
    
    printWaypoints(&navigator);
    
    double currentLat = 34.052235;    // Simulated Current Latitude (Los Angeles)
    double currentLon = -118.243683;   // Simulated Current Longitude (Los Angeles)

    navigateToNearestWaypoint(&navigator, currentLat, currentLon);
    
    return 0;
}