//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define MAX_POINTS 100
#define EARTH_RADIUS 6371.0 // Earth radius in kilometers

typedef struct {
    char name[30];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_POINTS];
    int count;
} Route;

double toRadians(double degree) {
    return degree * M_PI / 180.0;
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    double dLat = toRadians(lat2 - lat1);
    double dLon = toRadians(lon2 - lon1);
    
    lat1 = toRadians(lat1);
    lat2 = toRadians(lat2);

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c; // Distance in kilometers
}

void addLocation(Route *route, const char *name, double latitude, double longitude) {
    if (route->count < MAX_POINTS) {
        strncpy(route->locations[route->count].name, name, 30);
        route->locations[route->count].latitude = latitude;
        route->locations[route->count].longitude = longitude;
        route->count++;
    } else {
        printf("Route full, cannot add more locations.\n");
    }
}

void displayLocations(const Route *route) {
    printf("Stored Locations in Route:\n");
    for (int i = 0; i < route->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1,
               route->locations[i].name,
               route->locations[i].latitude,
               route->locations[i].longitude);
    }
}

double calculateTotalDistance(const Route *route) {
    double totalDistance = 0.0;
    for (int i = 0; i < route->count - 1; i++) {
        totalDistance += haversine(route->locations[i].latitude, route->locations[i].longitude,
                                   route->locations[i + 1].latitude, route->locations[i + 1].longitude);
    }
    return totalDistance;
}

double calculateDistanceBetween(const Location *loc1, const Location *loc2) {
    return haversine(loc1->latitude, loc1->longitude, loc2->latitude, loc2->longitude);
}

void navigate(Route *route, int startIndex, int endIndex) {
    if (startIndex < 0 || endIndex >= route->count || startIndex >= endIndex) {
        printf("Invalid navigation range.\n");
        return;
    }
    
    printf("Navigating from %s to %s:\n", route->locations[startIndex].name, route->locations[endIndex].name);
    for (int i = startIndex; i < endIndex; i++) {
        double distance = calculateDistanceBetween(&route->locations[i], &route->locations[i + 1]);
        printf("  - From %s to %s: %.2f km\n", route->locations[i].name, route->locations[i + 1].name, distance);
    }
    printf("Total Distance: %.2f km\n", calculateTotalDistance(route));
}

void clearRoute(Route *route) {
    route->count = 0;
}

int main() {
    Route myRoute = { .count = 0 };
    addLocation(&myRoute, "Start Point", 35.6895, 139.6917); // Tokyo
    addLocation(&myRoute, "Mid Point", 34.0522, -118.2437); // Los Angeles
    addLocation(&myRoute, "End Point", 51.5074, -0.1278); // London

    displayLocations(&myRoute);
    
    navigate(&myRoute, 0, 2); // Navigate from Start Point to End Point
    
    clearRoute(&myRoute); // Clear the Route
    printf("Route cleared. Number of locations: %d\n", myRoute.count);
    
    return 0;
}