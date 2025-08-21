//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_WAYPOINTS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double latitude;
    double longitude;
} Waypoint;

typedef struct {
    Waypoint waypoints[MAX_WAYPOINTS];
    int count;
} GPSNavigator;

void initNavigator(GPSNavigator* navigator) {
    navigator->count = 0;
}

int addWaypoint(GPSNavigator* navigator, const char* name, double latitude, double longitude) {
    if (navigator->count >= MAX_WAYPOINTS) {
        return -1;  // Navigation system is full
    }
    strcpy(navigator->waypoints[navigator->count].name, name);
    navigator->waypoints[navigator->count].latitude = latitude;
    navigator->waypoints[navigator->count].longitude = longitude;
    navigator->count++;
    return 0;  // Success
}

void printWaypoints(const GPSNavigator* navigator) {
    printf("Waypoints:\n");
    for (int i = 0; i < navigator->count; i++) {
        printf("%d: %s (Lat: %.6f, Long: %.6f)\n", i + 1,
            navigator->waypoints[i].name,
            navigator->waypoints[i].latitude,
            navigator->waypoints[i].longitude);
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    // Haversine formula to calculate distance between two geo coordinates
    const double R = 6371e3; // Earth radius in meters
    double phi1 = lat1 * M_PI / 180;
    double phi2 = lat2 * M_PI / 180;
    double deltaPhi = (lat2 - lat1) * M_PI / 180;
    double deltaLambda = (lon2 - lon1) * M_PI / 180;

    double a = sin(deltaPhi / 2) * sin(deltaPhi / 2) +
               cos(phi1) * cos(phi2) *
               sin(deltaLambda / 2) * sin(deltaLambda / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c;  // Distance in meters
}

void navigateToWaypoint(const GPSNavigator* navigator, int index) {
    if (index < 0 || index >= navigator->count) {
        printf("Invalid waypoint index.\n");
        return;
    }
    printf("Navigating to: %s\n", navigator->waypoints[index].name);
    printf("Directions:\n");
    printf("1. Head towards Latitude: %.6f, Longitude: %.6f\n",
           navigator->waypoints[index].latitude,
           navigator->waypoints[index].longitude);
}

void startNavigation(const GPSNavigator* navigator) {
    if (navigator->count == 0) {
        printf("No waypoints to navigate to.\n");
        return;
    }
    
    for (int i = 0; i < navigator->count; i++) {
        navigateToWaypoint(navigator, i);
        double nextLat = (i + 1 < navigator->count) ? navigator->waypoints[i + 1].latitude : navigator->waypoints[i].latitude;
        double nextLong = (i + 1 < navigator->count) ? navigator->waypoints[i + 1].longitude : navigator->waypoints[i].longitude;
        
        double distance = calculateDistance(navigator->waypoints[i].latitude, navigator->waypoints[i].longitude, nextLat, nextLong);
        printf("Distance to next waypoint: %.2f meters\n", distance);
        printf("Press Enter to continue...\n");
        getchar();  // Wait for user input to proceed
    }
}

int main() {
    GPSNavigator navigator;
    
    initNavigator(&navigator);

    // Example waypoints
    addWaypoint(&navigator, "Home", 40.7128, -74.0060);
    addWaypoint(&navigator, "Work", 40.7580, -73.9855);
    addWaypoint(&navigator, "Park", 40.7306, -73.9352);

    printWaypoints(&navigator);
    
    // Start navigation
    startNavigation(&navigator);
    
    return 0;
}