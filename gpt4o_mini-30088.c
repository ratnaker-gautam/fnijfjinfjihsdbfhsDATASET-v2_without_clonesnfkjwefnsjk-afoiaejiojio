//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} NavigationSystem;

void addLocation(NavigationSystem *navSystem, const char *name, double lat, double lon) {
    if (navSystem->count < MAX_LOCATIONS) {
        strcpy(navSystem->locations[navSystem->count].name, name);
        navSystem->locations[navSystem->count].latitude = lat;
        navSystem->locations[navSystem->count].longitude = lon;
        navSystem->count++;
    } else {
        printf("Cannot add more locations. Maximum limit reached.\n");
    }
}

double distance(double lat1, double lon1, double lat2, double lon2) {
    const double pi = 3.14159265358979323846;
    const double R = 6371; // Earth's radius in kilometers
    
    double dlat = (lat2 - lat1) * pi / 180.0;
    double dlon = (lon2 - lon1) * pi / 180.0;

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1 * pi / 180.0) * cos(lat2 * pi / 180.0) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return R * c;
}

void findNearestLocation(NavigationSystem *navSystem, double currentLat, double currentLon) {
    double minDistance = -1;
    Location nearest;

    for (int i = 0; i < navSystem->count; i++) {
        double dist = distance(currentLat, currentLon, navSystem->locations[i].latitude, navSystem->locations[i].longitude);
        if (minDistance < 0 || dist < minDistance) {
            minDistance = dist;
            nearest = navSystem->locations[i];
        }
    }

    if (minDistance >= 0) {
        printf("Nearest Location: %s (%.6f, %.6f) - Distance: %.2f km\n",
               nearest.name, nearest.latitude, nearest.longitude, minDistance);
    } else {
        printf("No locations available.\n");
    }
}

void printLocations(NavigationSystem *navSystem) {
    printf("Locations:\n");
    for (int i = 0; i < navSystem->count; i++) {
        printf("%d: %s (%.6f, %.6f)\n", 
               i + 1, navSystem->locations[i].name, 
               navSystem->locations[i].latitude, 
               navSystem->locations[i].longitude);
    }
}

int main() {
    NavigationSystem navSystem;
    navSystem.count = 0;

    addLocation(&navSystem, "Home", 12.9715987, 77.594566);
    addLocation(&navSystem, "Office", 12.935223, 77.624405);
    addLocation(&navSystem, "Park", 12.925770, 77.612191);
    addLocation(&navSystem, "Mall", 12.926787, 77.617868);

    printLocations(&navSystem);

    double currentLat, currentLon;
    printf("Enter your current latitude: ");
    scanf("%lf", &currentLat);
    printf("Enter your current longitude: ");
    scanf("%lf", &currentLon);

    findNearestLocation(&navSystem, currentLat, currentLon);

    return 0;
}