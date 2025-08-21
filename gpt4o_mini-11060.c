//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Map;

void initMap(Map *map) {
    map->count = 0;
}

void addLocation(Map *map, const char *name, double lat, double lon) {
    if (map->count < MAX_LOCATIONS) {
        strncpy(map->locations[map->count].name, name, MAX_NAME_LEN);
        map->locations[map->count].latitude = lat;
        map->locations[map->count].longitude = lon;
        map->count++;
    } else {
        fprintf(stderr, "Map location limit reached!\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371; // Radius of the Earth in kilometers
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;
    
    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(dLon / 2) * sin(dLon / 2);
 
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c; // Distance in kilometers
}

void findNearestLocation(const Map *map, double userLat, double userLon) {
    if (map->count == 0) {
        fprintf(stderr, "No locations on the map!\n");
        return;
    }

    double minDistance = -1;
    const Location *nearest = NULL;

    for (int i = 0; i < map->count; i++) {
        double distance = calculateDistance(userLat, userLon, map->locations[i].latitude, map->locations[i].longitude);
        if (minDistance == -1 || distance < minDistance) {
            minDistance = distance;
            nearest = &map->locations[i];
        }
    }

    if (nearest) {
        printf("Nearest location: %s, Distance: %.2f km\n", nearest->name, minDistance);
    }
}

void printMap(const Map *map) {
    printf("Current Map Locations:\n");
    for (int i = 0; i < map->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i+1, map->locations[i].name, map->locations[i].latitude, map->locations[i].longitude);
    }
}

int main() {
    Map myMap;
    
    initMap(&myMap);
    
    addLocation(&myMap, "Home", 40.7128, -74.0060);
    addLocation(&myMap, "Work", 40.7580, -73.9855);
    addLocation(&myMap, "Park", 40.7851, -73.9683);
    
    printf("WELCOME TO GPS NAVIGATION SIMULATOR!\n\n");

    char command[10];
    double userLat, userLon;

    while (1) {
        printf("Enter your current location (latitude longitude) or type 'exit' to leave: ");
        fgets(command, sizeof(command), stdin);
        
        if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting the GPS Navigation Simulator. Safe travels!\n");
            break;
        }

        if (sscanf(command, "%lf %lf", &userLat, &userLon) != 2) {
            fprintf(stderr, "Invalid input! Please enter in the format: latitude longitude\n");
            continue;
        }

        printf("\nYour location: Latitude: %.6f, Longitude: %.6f\n", userLat, userLon);
        findNearestLocation(&myMap, userLat, userLon);
        
        printf("\nHere’s the map of stored locations:\n");
        printMap(&myMap);
        
        printf("\n-------------------------------------------------\n\n");
    }

    return 0;
}