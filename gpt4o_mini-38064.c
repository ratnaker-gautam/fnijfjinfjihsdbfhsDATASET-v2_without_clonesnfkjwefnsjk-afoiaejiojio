//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: minimalist
#include <stdio.h>
#include <string.h>

#define MAX_LOCATIONS 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Map;

void initMap(Map *map) {
    map->count = 0;
}

void addLocation(Map *map, const char *name, float lat, float lon) {
    if (map->count < MAX_LOCATIONS) {
        strncpy(map->locations[map->count].name, name, MAX_NAME_LENGTH);
        map->locations[map->count].latitude = lat;
        map->locations[map->count].longitude = lon;
        map->count++;
    }
}

float calculateDistance(float lat1, float lon1, float lat2, float lon2) {
    return ((lat2 - lat1) * (lat2 - lat1)) + ((lon2 - lon1) * (lon2 - lon1));
}

const char* navigate(Map *map, const char *start, const char *destination) {
    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->locations[i].name, start) == 0) {
            for (int j = 0; j < map->count; j++) {
                if (strcmp(map->locations[j].name, destination) == 0) {
                    return "Head towards the destination!";
                }
            }
        }
    }
    return "Route not found!";
}

int main() {
    Map myMap;
    initMap(&myMap);
    
    addLocation(&myMap, "Home", 40.7128, -74.0060);
    addLocation(&myMap, "Work", 40.7061, -74.0087);
    addLocation(&myMap, "Park", 40.7306, -73.9352);
    addLocation(&myMap, "Mall", 40.7465, -73.9752);
    addLocation(&myMap, "Cafe", 40.7420, -73.9897);

    char start[MAX_NAME_LENGTH], destination[MAX_NAME_LENGTH];

    printf("Enter starting point: ");
    fgets(start, MAX_NAME_LENGTH, stdin);
    start[strcspn(start, "\n")] = '\0';  

    printf("Enter destination point: ");
    fgets(destination, MAX_NAME_LENGTH, stdin);
    destination[strcspn(destination, "\n")] = '\0';  

    const char* result = navigate(&myMap, start, destination);
    printf("%s\n", result);

    return 0;
}