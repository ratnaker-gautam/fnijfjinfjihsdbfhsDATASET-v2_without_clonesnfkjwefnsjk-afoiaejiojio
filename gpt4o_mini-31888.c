//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 30
#define MAX_PATH_LENGTH 100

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
        printf("Map is full, cannot add more locations!\n");
    }
}

void displayMap(Map *map) {
    printf("Current Locations on the Map:\n");
    for (int i = 0; i < map->count; i++) {
        printf("%d: %s (%.4f, %.4f)\n", i + 1, map->locations[i].name, 
                map->locations[i].latitude, map->locations[i].longitude);
    }
}

float calculateDistance(float lat1, float lon1, float lat2, float lon2) {
    // Simple Euclidean Distance for simulation purposes
    return sqrt((lat2 - lat1) * (lat2 - lat1) + (lon2 - lon1) * (lon2 - lon1));
}

void findBestRoute(Map *map, const char *startName, const char *endName) {
    int startIdx = -1, endIdx = -1;
    
    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->locations[i].name, startName) == 0) {
            startIdx = i;
        }
        if (strcmp(map->locations[i].name, endName) == 0) {
            endIdx = i;
        }
    }

    if (startIdx == -1 || endIdx == -1) {
        printf("One or both locations not found!\n");
        return;
    }

    float distance = calculateDistance(
        map->locations[startIdx].latitude, map->locations[startIdx].longitude,
        map->locations[endIdx].latitude, map->locations[endIdx].longitude
    );

    printf("The distance from %s to %s is: %.2f units.\n",
           map->locations[startIdx].name, map->locations[endIdx].name, distance);
}

void interactiveMode(Map *map) {
    char command[MAX_PATH_LENGTH];
    char startLocation[MAX_NAME_LENGTH];
    char endLocation[MAX_NAME_LENGTH];

    while (1) {
        printf("\nEnter a command: (ADD, SHOW, FIND, EXIT) > ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "ADD") == 0) {
            char name[MAX_NAME_LENGTH];
            float lat, lon;

            printf("Enter location name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0; // Remove newline
            
            printf("Enter latitude: ");
            scanf("%f", &lat);
            printf("Enter longitude: ");
            scanf("%f", &lon);
            getchar(); // Clear newline

            addLocation(map, name, lat, lon);
        } 
        else if (strcmp(command, "SHOW") == 0) {
            displayMap(map);
        } 
        else if (strcmp(command, "FIND") == 0) {
            printf("Enter start location: ");
            fgets(startLocation, sizeof(startLocation), stdin);
            startLocation[strcspn(startLocation, "\n")] = 0;

            printf("Enter end location: ");
            fgets(endLocation, sizeof(endLocation), stdin);
            endLocation[strcspn(endLocation, "\n")] = 0;

            findBestRoute(map, startLocation, endLocation);
        } 
        else if (strcmp(command, "EXIT") == 0) {
            printf("Exiting...\n");
            break;
        } 
        else {
            printf("Unknown command! Please try again.\n");
        }
    }
}

int main() {
    Map myMap;
    initializeMap(&myMap);
    interactiveMode(&myMap);
    return 0;
}