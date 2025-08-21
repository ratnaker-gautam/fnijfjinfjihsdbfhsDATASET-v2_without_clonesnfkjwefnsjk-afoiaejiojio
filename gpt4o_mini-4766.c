//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371 // in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Map;

void initializeMap(Map* map) {
    map->count = 0;
}

void addLocation(Map* map, char* name, double latitude, double longitude) {
    if (map->count < MAX_LOCATIONS) {
        strcpy(map->locations[map->count].name, name);
        map->locations[map->count].latitude = latitude;
        map->locations[map->count].longitude = longitude;
        map->count++;
    } else {
        printf("Max locations reached!\n");
    }
}

double toRadians(double degree) {
    return degree * (M_PI / 180);
}

double calculateDistance(Location loc1, Location loc2) {
    double lat1 = toRadians(loc1.latitude);
    double lat2 = toRadians(loc2.latitude);
    double dlat = toRadians(loc2.latitude - loc1.latitude);
    double dlon = toRadians(loc2.longitude - loc1.longitude);

    double a = sin(dlat/2) * sin(dlat/2) +
               cos(lat1) * cos(lat2) *
               sin(dlon/2) * sin(dlon/2);

    double c = 2 * atan2(sqrt(a), sqrt(1-a));

    return EARTH_RADIUS * c; // Distance in kilometers
}

void printLocations(Map* map) {
    printf("Available Locations:\n");
    for (int i = 0; i < map->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1, map->locations[i].name, map->locations[i].latitude, map->locations[i].longitude);
    }
}

void findNearestLocation(Map* map, double userLat, double userLon) {
    Location userLocation = {"User Location", userLat, userLon};
    double minDistance = -1;
    int nearestIndex = -1;

    for (int i = 0; i < map->count; i++) {
        double distance = calculateDistance(userLocation, map->locations[i]);
        if (minDistance == -1 || distance < minDistance) {
            minDistance = distance;
            nearestIndex = i;
        }
    }

    if (nearestIndex != -1) {
        printf("Nearest Location: %s (Distance: %.2f km)\n", map->locations[nearestIndex].name, minDistance);
    } else {
        printf("No locations available to calculate distance.\n");
    }
}

int main() {
    Map myMap;
    initializeMap(&myMap);

    addLocation(&myMap, "Central Park", 40.785091, -73.968285);
    addLocation(&myMap, "Statue of Liberty", 40.689247, -74.044502);
    addLocation(&myMap, "Brooklyn Bridge", 40.7061, -73.9969);
    addLocation(&myMap, "Times Square", 40.7580, -73.9855);

    printLocations(&myMap);

    double userLatitude, userLongitude;

    printf("Enter your location (latitude and longitude): ");
    scanf("%lf %lf", &userLatitude, &userLongitude);

    findNearestLocation(&myMap, userLatitude, userLongitude);

    return 0;
}