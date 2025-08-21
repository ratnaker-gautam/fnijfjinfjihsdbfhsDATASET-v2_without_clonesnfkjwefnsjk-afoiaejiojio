//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int size;
} Map;

void addLocation(Map* map, const char* name, float latitude, float longitude) {
    if (map->size >= MAX_LOCATIONS) {
        printf("Cannot add more locations! Max limit reached.\n");
        return;
    }

    strncpy(map->locations[map->size].name, name, MAX_NAME_LENGTH - 1);
    map->locations[map->size].latitude = latitude;
    map->locations[map->size].longitude = longitude;
    map->size++;
    printf("Location '%s' added successfully!\n", name);
}

float calculateDistance(float lat1, float lon1, float lat2, float lon2) {
    // Haversine formula to calculate the distance between two coordinates
    const float R = 6371.0; // Radius of Earth in kilometers
    float dLat = (lat2 - lat1) * (3.14159 / 180.0);
    float dLon = (lon2 - lon1) * (3.14159 / 180.0);
    lat1 = lat1 * (3.14159 / 180.0); 
    lat2 = lat2 * (3.14159 / 180.0); 

    float a = sin(dLat/2) * sin(dLat/2) + cos(lat1) * cos(lat2) * sin(dLon/2) * sin(dLon/2);
    float c = 2 * atan2(sqrt(a), sqrt(1-a)); 
    return R * c; // Distance in kilometers
}

void navigate(Map *map, const char *startName, const char *endName) {
    Location *start = NULL;
    Location *end = NULL;

    for (int i = 0; i < map->size; i++) {
        if (strcmp(map->locations[i].name, startName) == 0) {
            start = &map->locations[i];
        }
        if (strcmp(map->locations[i].name, endName) == 0) {
            end = &map->locations[i];
        }
    }

    if (start && end) {
        float distance = calculateDistance(start->latitude, start->longitude, end->latitude, end->longitude);
        printf("Navigating from '%s' to '%s'.\n", start->name, end->name);
        printf("Distance: %.2f km.\n", distance);
    } else {
        printf("Error: One or both locations not found!\n");
    }
}

int main() {
    Map myMap;
    myMap.size = 0;

    printf("Welcome to the GPS Navigation Simulation!\n");
    printf("Let's fill up our map with some exciting locations...\n\n");

    addLocation(&myMap, "Home", 37.7749, -122.4194);
    addLocation(&myMap, "Work", 37.3382, -121.8863);
    addLocation(&myMap, "Park", 37.4419, -122.1430);
    addLocation(&myMap, "Mall", 37.4880, -122.2312);
    addLocation(&myMap, "Train Station", 37.5890, -122.1697);

    printf("\nReady to navigate!\n");
    
    char startLocation[MAX_NAME_LENGTH];
    char endLocation[MAX_NAME_LENGTH];

    printf("\nEnter starting location: ");
    fgets(startLocation, MAX_NAME_LENGTH, stdin);
    startLocation[strcspn(startLocation, "\n")] = 0; // Remove newline

    printf("Enter destination location: ");
    fgets(endLocation, MAX_NAME_LENGTH, stdin);
    endLocation[strcspn(endLocation, "\n")] = 0; // Remove newline

    navigate(&myMap, startLocation, endLocation);

    return 0;
}