//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_NAME_LENGTH 50
#define EARTH_RADIUS 6371.0 // in kilometers

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location points[MAX_POINTS];
    int count;
} Route;

void addLocation(Route *route, const char *name, double latitude, double longitude) {
    if (route->count < MAX_POINTS) {
        strncpy(route->points[route->count].name, name, MAX_NAME_LENGTH);
        route->points[route->count].latitude = latitude;
        route->points[route->count].longitude = longitude;
        route->count++;
        printf("Added: %s at (%lf, %lf)\n", name, latitude, longitude);
    } else {
        printf("Route is full. Cannot add more locations.\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = (lat2 - lat1) * M_PI / 180.0;
    double dlon = (lon2 - lon1) * M_PI / 180.0;
    
    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c; // returns distance in kilometers
}

void displayRoute(Route *route) {
    printf("Route:\n");
    for (int i = 0; i < route->count; i++) {
        printf("%d: %s at (%.6lf, %.6lf)\n", i + 1, route->points[i].name, 
                route->points[i].latitude, route->points[i].longitude);
    }
}

double calculateTotalDistance(Route *route) {
    double totalDistance = 0.0;
    for (int i = 0; i < route->count - 1; i++) {
        totalDistance += calculateDistance(route->points[i].latitude, route->points[i].longitude,
                                           route->points[i + 1].latitude, route->points[i + 1].longitude);
    }
    return totalDistance;
}

void printDistanceBetweenPoints(Route *route, int startIdx, int endIdx) {
    if (startIdx >= 0 && endIdx < route->count) {
        double distance = calculateDistance(route->points[startIdx].latitude, route->points[startIdx].longitude,
                                             route->points[endIdx].latitude, route->points[endIdx].longitude);
        printf("Distance from %s to %s: %.2f km\n", route->points[startIdx].name, route->points[endIdx].name, distance);
    } else {
        printf("Invalid indices for distance calculation.\n");
    }
}

int main() {
    Route myRoute = { .count = 0 };
    
    addLocation(&myRoute, "Starting Point", 37.7749, -122.4194); // San Francisco
    addLocation(&myRoute, "Point A", 34.0522, -118.2437); // Los Angeles
    addLocation(&myRoute, "Point B", 36.1699, -115.1398); // Las Vegas
    addLocation(&myRoute, "Point C", 39.7392, -104.9903); // Denver

    displayRoute(&myRoute);
    
    double totalDistance = calculateTotalDistance(&myRoute);
    printf("Total Distance of Route: %.2f km\n", totalDistance);
    
    // Print distance between specific points
    printDistanceBetweenPoints(&myRoute, 0, 1); // SF to LA
    printDistanceBetweenPoints(&myRoute, 1, 2); // LA to LV
    printDistanceBetweenPoints(&myRoute, 2, 3); // LV to Denver

    return 0;
}