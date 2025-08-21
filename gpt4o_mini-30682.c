//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
} Route;

void initializeRoute(Route *route) {
    route->count = 0;
}

void addLocation(Route *route, const char *name, double latitude, double longitude) {
    if (route->count >= MAX_LOCATIONS) {
        printf("Cannot add more locations. Maximum limit reached.\n");
        return;
    }
    
    strncpy(route->locations[route->count].name, name, MAX_NAME_LENGTH);
    route->locations[route->count].latitude = latitude;
    route->locations[route->count].longitude = longitude;
    route->count++;
}

void displayRoute(const Route *route) {
    if (route->count == 0) {
        printf("Route is empty.\n");
        return;
    }
    
    printf("Current Route:\n");
    for (int i = 0; i < route->count; i++) {
        printf("Location %d: %s (Lat: %.6f, Lon: %.6f)\n", 
               i + 1, route->locations[i].name, 
               route->locations[i].latitude, 
               route->locations[i].longitude);
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Earth radius in kilometers
    double dLat = (lat2 - lat1) * (3.14159265359 / 180);
    double dLon = (lon2 - lon1) * (3.14159265359 / 180);
    
    lat1 = lat1 * (3.14159265359 / 180);
    lat2 = lat2 * (3.14159265359 / 180);
    
    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return R * c; // Distance in kilometers
}

void findClosestLocation(const Route *route, double userLat, double userLon) {
    if (route->count == 0) {
        printf("Route is empty. Cannot find closest location.\n");
        return;
    }
    
    double closestDistance = -1;
    int closestIndex = -1;
    
    for (int i = 0; i < route->count; i++) {
        double distance = calculateDistance(userLat, userLon, 
                                            route->locations[i].latitude,
                                            route->locations[i].longitude);
        if (closestDistance < 0 || distance < closestDistance) {
            closestDistance = distance;
            closestIndex = i;
        }
    }
    
    if (closestIndex != -1) {
        printf("Closest location: %s (Distance: %.2f km)\n", 
               route->locations[closestIndex].name, closestDistance);
    }
}

int main() {
    Route myRoute;
    initializeRoute(&myRoute);
    
    addLocation(&myRoute, "Home", 40.712776, -74.005974);
    addLocation(&myRoute, "Work", 40.7580, -73.9855);
    addLocation(&myRoute, "Park", 40.785091, -73.968285);
    
    displayRoute(&myRoute);
    
    double userLatitude = 40.730610;  // Example user location
    double userLongitude = -73.935242;
    
    findClosestLocation(&myRoute, userLatitude, userLongitude);
    
    return 0;
}