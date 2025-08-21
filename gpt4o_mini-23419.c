//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LOCATIONS 100

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Map;

void initializeMap(Map *map) {
    map->count = 0;
}

void addLocation(Map *map, const char *name, double latitude, double longitude) {
    if (map->count < MAX_LOCATIONS) {
        strncpy(map->locations[map->count].name, name, 50);
        map->locations[map->count].latitude = latitude;
        map->locations[map->count].longitude = longitude;
        map->count++;
    } else {
        printf("Max locations reached!\n");
    }
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Radius of Earth in kilometers

    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c; // Distance in kilometers
}

void findNearestLocation(Map *map, double userLat, double userLon) {
    int nearestIndex = -1;
    double nearestDistance = -1;

    for (int i = 0; i < map->count; i++) {
        double distance = haversine(userLat, userLon, map->locations[i].latitude, map->locations[i].longitude);
        if (nearestDistance < 0 || distance < nearestDistance) {
            nearestDistance = distance;
            nearestIndex = i;
        }
    }

    if (nearestIndex >= 0) {
        printf("Nearest Location:\n");
        printf("Name: %s\n", map->locations[nearestIndex].name);
        printf("Distance: %.2f km\n", nearestDistance);
    } else {
        printf("No locations found.\n");
    }
}

void displayMap(Map *map) {
    printf("Locations on the map:\n");
    for (int i = 0; i < map->count; i++) {
        printf("Location %d: %s, Latitude: %.4f, Longitude: %.4f\n",
               i + 1,
               map->locations[i].name,
               map->locations[i].latitude,
               map->locations[i].longitude);
    }
}

int main() {
    Map map;
    initializeMap(&map);

    addLocation(&map, "Central Park", 40.785091, -73.968285);
    addLocation(&map, "Statue of Liberty", 40.689247, -74.044502);
    addLocation(&map, "Times Square", 40.7580, -73.9855);
    addLocation(&map, "Empire State Building", 40.748817, -73.985428);

    displayMap(&map);

    double userLat, userLon;
    printf("Enter your latitude: ");
    scanf("%lf", &userLat);
    printf("Enter your longitude: ");
    scanf("%lf", &userLon);

    findNearestLocation(&map, userLat, userLon);

    return 0;
}