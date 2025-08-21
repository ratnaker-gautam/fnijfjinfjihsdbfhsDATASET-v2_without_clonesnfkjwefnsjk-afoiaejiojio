//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int x, y;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} Map;

void initializeMap(Map *map) {
    map->count = 0;
    
    // Adding fictional locations
    strcpy(map->locations[map->count++].name, "Town Square");
    map->locations[map->count - 1].x = 0; map->locations[map->count - 1].y = 0;
    
    strcpy(map->locations[map->count++].name, "Library");
    map->locations[map->count - 1].x = 1; map->locations[map->count - 1].y = 2;
    
    strcpy(map->locations[map->count++].name, "Grocery Store");
    map->locations[map->count - 1].x = 3; map->locations[map->count - 1].y = 1;
    
    strcpy(map->locations[map->count++].name, "Park");
    map->locations[map->count - 1].x = 4; map->locations[map->count - 1].y = 0;
    
    strcpy(map->locations[map->count++].name, "Museum");
    map->locations[map->count - 1].x = 2; map->locations[map->count - 1].y = -1;
}

void printMap(const Map *map) {
    printf("Available locations:\n");
    for (int i = 0; i < map->count; i++) {
        printf("%d. %s (Coordinates: %d, %d)\n", i + 1, 
            map->locations[i].name, 
            map->locations[i].x, 
            map->locations[i].y);
    }
    printf("\n");
}

Location* getLocationByName(Map *map, const char *name) {
    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->locations[i].name, name) == 0) {
            return &map->locations[i];
        }
    }
    return NULL;
}

void calculateDistance(const Location *current, const Location *destination) {
    int distanceX = destination->x - current->x;
    int distanceY = destination->y - current->y;
    double distance = sqrt(distanceX * distanceX + distanceY * distanceY);
    
    printf("Distance from %s to %s: %.2f units\n", 
        current->name, 
        destination->name, 
        distance);
}

void simulateNavigation(Map *map) {
    char input[MAX_NAME_LENGTH * 2];
    printf("Welcome to the GPS Navigation Simulation!\n");
    printMap(map);
    
    printf("Please enter your current location: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline
    
    Location *currentLocation = getLocationByName(map, input);
    if (!currentLocation) {
        printf("Location not found.\n");
        return;
    }

    while (1) {
        printf("Current location: %s\n", currentLocation->name);
        printf("Where would you like to go? (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove trailing newline
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting simulation. Safe travels!\n");
            break;
        }
        
        Location *destinationLocation = getLocationByName(map, input);
        if (!destinationLocation) {
            printf("Destination not found. Please try again.\n");
        } else {
            calculateDistance(currentLocation, destinationLocation);
            currentLocation = destinationLocation; // Update current location
        }
    }
}

int main() {
    Map cityMap;
    initializeMap(&cityMap);
    
    simulateNavigation(&cityMap);
    
    return 0;
}