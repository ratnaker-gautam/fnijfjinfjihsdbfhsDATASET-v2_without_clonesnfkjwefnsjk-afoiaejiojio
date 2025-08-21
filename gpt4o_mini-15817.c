//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROUTES 10
#define MAX_LOCATIONS 50
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    char name[NAME_LENGTH];
    int locationCount;
    Location locations[MAX_LOCATIONS];
} Route;

void initializeRoute(Route *route, const char *name) {
    strncpy(route->name, name, NAME_LENGTH);
    route->locationCount = 0;
}

void addLocationToRoute(Route *route, const char *name, double latitude, double longitude) {
    if (route->locationCount < MAX_LOCATIONS) {
        strncpy(route->locations[route->locationCount].name, name, NAME_LENGTH);
        route->locations[route->locationCount].latitude = latitude;
        route->locations[route->locationCount].longitude = longitude;
        route->locationCount++;
    } else {
        printf("Route is full, cannot add more locations.\n");
    }
}

void printRoute(const Route *route) {
    printf("Route: %s\n", route->name);
    for (int i = 0; i < route->locationCount; i++) {
        printf("    %s: (%.6f, %.6f)\n", route->locations[i].name, route->locations[i].latitude, route->locations[i].longitude);
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    // Simple Haversine formula for distance calculation
    const double R = 6371; // Radius of the earth in km
    double dLat = (lat2 - lat1) * (3.1415926535 / 180.0);
    double dLon = (lon2 - lon1) * (3.1415926535 / 180.0);
    double a = 
        sin(dLat/2) * sin(dLat/2) +
        cos(lat1 * (3.1415926535 / 180.0)) * cos(lat2 * (3.1415926535 / 180.0)) *
        sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return R * c; // Distance in km
}

void navigateRoute(const Route *route) {
    if (route->locationCount == 0) {
        printf("No locations to navigate.\n");
        return;
    }

    for (int i = 0; i < route->locationCount - 1; i++) {
        printf("Navigating from %s to %s...\n", route->locations[i].name, route->locations[i + 1].name);
        double distance = calculateDistance(route->locations[i].latitude, route->locations[i].longitude, 
                                             route->locations[i + 1].latitude, route->locations[i + 1].longitude);
        printf("Distance: %.2f km\n", distance);
    }
    printf("Arrived at destination: %s\n", route->locations[route->locationCount - 1].name);
}

int main() {
    Route routes[MAX_ROUTES];
    int routeCount = 0;

    initializeRoute(&routes[routeCount++], "City Tour");
    addLocationToRoute(&routes[0], "Starting Point", 40.7128, -74.0060); // New York
    addLocationToRoute(&routes[0], "Central Park", 40.7851, -73.9683);
    addLocationToRoute(&routes[0], "Brooklyn Bridge", 40.7061, -73.9969);
    addLocationToRoute(&routes[0], "Times Square", 40.7580, -73.9855);

    initializeRoute(&routes[routeCount++], "Nature Retreat");
    addLocationToRoute(&routes[1], "Nature Park Entrance", 34.0522, -118.2437); // Los Angeles
    addLocationToRoute(&routes[1], "Lake View", 34.0622, -118.2496);
    addLocationToRoute(&routes[1], "Mountain Peak", 34.0739, -118.3052);

    for (int i = 0; i < routeCount; i++) {
        printRoute(&routes[i]);
        navigateRoute(&routes[i]);
        printf("\n");
    }

    return 0;
}