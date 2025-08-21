//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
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

void addLocation(Map* map, const char* name, double latitude, double longitude) {
    if (map->count < MAX_LOCATIONS) {
        strncpy(map->locations[map->count].name, name, NAME_LENGTH);
        map->locations[map->count].latitude = latitude;
        map->locations[map->count].longitude = longitude;
        map->count++;
    } else {
        printf("Error: Map is full, cannot add more locations.\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    // Haversine formula to calculate distance between two points on the Earth
    const double R = 6371.0; // Radius of the Earth in kilometers
    double dLat = (lat2 - lat1) * 3.14159265358979323846 / 180.0;
    double dLon = (lon2 - lon1) * 3.14159265358979323846 / 180.0;
    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1 * 3.14159265358979323846 / 180.0) * cos(lat2 * 3.14159265358979323846 / 180.0) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c; // Distance in kilometers
}

void findShortestRoute(Map* map, const char* startLocation, const char* endLocation) {
    Location* start = NULL;
    Location* end = NULL;

    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->locations[i].name, startLocation) == 0) {
            start = &map->locations[i];
        }
        if (strcmp(map->locations[i].name, endLocation) == 0) {
            end = &map->locations[i];
        }
    }

    if (!start || !end) {
        printf("Error: One of the locations was not found.\n");
        return;
    }

    double distance = calculateDistance(start->latitude, start->longitude, end->latitude, end->longitude);
    printf("Shortest route from %s to %s is %.2f km.\n", start->name, end->name, distance);
}

int main() {
    Map map;
    initializeMap(&map);

    // Adding locations to the map
    addLocation(&map, "Home", 40.7128, -74.0060);
    addLocation(&map, "Work", 40.7580, -73.9855);
    addLocation(&map, "Park", 40.7851, -73.9683);
    addLocation(&map, "Cafe", 40.7306, -73.9352);
    
    // User input for start and end locations
    char startLocation[NAME_LENGTH], endLocation[NAME_LENGTH];

    printf("Enter the start location: ");
    fgets(startLocation, NAME_LENGTH, stdin);
    startLocation[strcspn(startLocation, "\n")] = 0; // Remove newline

    printf("Enter the end location: ");
    fgets(endLocation, NAME_LENGTH, stdin);
    endLocation[strcspn(endLocation, "\n")] = 0; // Remove newline

    // Finding and displaying the shortest route
    findShortestRoute(&map, startLocation, endLocation);

    return 0;
}