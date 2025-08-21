//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: safe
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
    int count;
} Map;

// Function prototypes
void initializeMap(Map* map);
void displayLocations(const Map* map);
void navigateTo(const Map* map, const char* destination);

int main() {
    Map map;
    char destination[MAX_NAME_LENGTH];

    initializeMap(&map);
    printf("Welcome to the GPS Navigation Simulation!\n");
    
    while (1) {
        printf("\nAvailable locations:\n");
        displayLocations(&map);
        
        printf("Enter your destination (or type 'exit' to quit): ");
        fgets(destination, sizeof(destination), stdin);
        destination[strcspn(destination, "\n")] = 0; // Remove the newline character

        if (strcmp(destination, "exit") == 0) {
            printf("Exiting GPS Navigation Simulation. Safe travels!\n");
            break;
        }

        navigateTo(&map, destination);
    }

    return 0;
}

void initializeMap(Map* map) {
    map->count = 0;

    // Adding some predefined locations
    strcpy(map->locations[map->count].name, "Home");
    map->locations[map->count].latitude = 40.7128;
    map->locations[map->count].longitude = -74.0060;
    map->count++;

    strcpy(map->locations[map->count].name, "Office");
    map->locations[map->count].latitude = 40.7306;
    map->locations[map->count].longitude = -73.9352;
    map->count++;

    strcpy(map->locations[map->count].name, "Park");
    map->locations[map->count].latitude = 40.7851;
    map->locations[map->count].longitude = -73.9683;
    map->count++;

    strcpy(map->locations[map->count].name, "Mall");
    map->locations[map->count].latitude = 40.7580;
    map->locations[map->count].longitude = -73.9855;
    map->count++;

    strcpy(map->locations[map->count].name, "Library");
    map->locations[map->count].latitude = 40.7470;
    map->locations[map->count].longitude = -73.9820;
    map->count++;
}

void displayLocations(const Map* map) {
    for (int i = 0; i < map->count; i++) {
        printf("%d. %s (Lat: %.4f, Long: %.4f)\n", i + 1, map->locations[i].name, 
                  map->locations[i].latitude, map->locations[i].longitude);
    }
}

void navigateTo(const Map* map, const char* destination) {
    for (int i = 0; i < map->count; i++) {
        if (strcmp(map->locations[i].name, destination) == 0) {
            printf("Calculating route to %s...\n", destination);
            printf("Route found: Head northwest for 2 miles, then turn right.\n");
            printf("You have arrived at %s (Lat: %.4f, Long: %.4f).\n", 
                    destination, map->locations[i].latitude, map->locations[i].longitude);
            return;
        }
    }
    printf("Location '%s' not found in the map.\n", destination);
}