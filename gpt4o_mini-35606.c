//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Map;

void initializeMap(Map *map) {
    map->count = 0;
}

void addLocation(Map *map, const char *name, float latitude, float longitude) {
    if (map->count < MAX_LOCATIONS) {
        strcpy(map->locations[map->count].name, name);
        map->locations[map->count].latitude = latitude;
        map->locations[map->count].longitude = longitude;
        map->count++;
    } else {
        printf("Unable to add location. Maximum limit reached.\n");
    }
}

void displayLocations(const Map *map) {
    printf("Available Locations:\n");
    for (int i = 0; i < map->count; i++) {
        printf("%d: %s (Lat: %.6f, Long: %.6f)\n", i + 1, 
               map->locations[i].name, map->locations[i].latitude, map->locations[i].longitude);
    }
}

void calculateDistance(float lat1, float lon1, float lat2, float lon2, float *distance) {
    const float R = 6371.0; // Radius of Earth in kilometers
    float dLat = (lat2 - lat1) * (3.14159265358979 / 180.0);
    float dLon = (lon2 - lon1) * (3.14159265358979 / 180.0);

    lat1 = lat1 * (3.14159265358979 / 180.0);
    lat2 = lat2 * (3.14159265358979 / 180.0);

    float a = sin(dLat / 2) * sin(dLat / 2) +
              cos(lat1) * cos(lat2) *
              sin(dLon / 2) * sin(dLon / 2);
    float c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    *distance = R * c; // Distance in kilometers
}

void navigate(Map *map) {
    char startName[MAX_NAME_LENGTH];
    char endName[MAX_NAME_LENGTH];
    
    printf("Enter start location: ");
    scanf("%s", startName);
    
    printf("Enter end location: ");
    scanf("%s", endName);
    
    Location *startLocation = NULL;
    Location *endLocation = NULL;

    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->locations[i].name, startName) == 0) {
            startLocation = &map->locations[i];
        }
        if (strcmp(map->locations[i].name, endName) == 0) {
            endLocation = &map->locations[i];
        }
    }

    if (startLocation && endLocation) {
        float distance;
        calculateDistance(startLocation->latitude, startLocation->longitude, 
                          endLocation->latitude, endLocation->longitude, 
                          &distance);
        printf("Distance from %s to %s: %.2f km\n", startLocation->name, endLocation->name, distance);
    } else {
        printf("One of the specified locations does not exist.\n");
    }
}

int main() {
    Map map;
    initializeMap(&map);

    addLocation(&map, "Home", 37.774929, -122.419418);
    addLocation(&map, "Work", 37.784929, -122.409418);
    addLocation(&map, "Park", 37.769929, -122.427418);
    
    displayLocations(&map);
    navigate(&map);

    return 0;
}