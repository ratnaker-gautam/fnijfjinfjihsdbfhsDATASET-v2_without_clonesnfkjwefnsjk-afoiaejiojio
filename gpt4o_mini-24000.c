//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigator;

void initializeNavigator(GPSNavigator *navigator) {
    navigator->count = 0;  // Start with zero locations
}

void addLocation(GPSNavigator *navigator, const char *name, double lat, double lon) {
    if (navigator->count < MAX_LOCATIONS) {
        strncpy(navigator->locations[navigator->count].name, name, MAX_NAME_LENGTH);
        navigator->locations[navigator->count].latitude = lat;
        navigator->locations[navigator->count].longitude = lon;
        navigator->count++;
    } else {
        printf("Error: Maximum locations reached. Cannot add more!\n");
    }
}

void displayLocations(GPSNavigator *navigator) {
    printf("------------ Locations ------------\n");
    for (int i = 0; i < navigator->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", 
               i + 1, 
               navigator->locations[i].name, 
               navigator->locations[i].latitude, 
               navigator->locations[i].longitude);
    }
    printf("------------------------------------\n");
}

void navigateTo(GPSNavigator *navigator, int index) {
    if (index >= 0 && index < navigator->count) {
        printf("Navigating to: %s (Lat: %.6f, Lon: %.6f)\n", 
               navigator->locations[index].name, 
               navigator->locations[index].latitude, 
               navigator->locations[index].longitude);
    } else {
        printf("Error: Invalid location index!\n");
    }
}

int main() {
    GPSNavigator navigator;
    initializeNavigator(&navigator);

    // Adding some predefined locations
    addLocation(&navigator, "Home", 37.7749, -122.4194);
    addLocation(&navigator, "Office", 34.0522, -118.2437);
    addLocation(&navigator, "Library", 40.7128, -74.0060);
    addLocation(&navigator, "Park", 42.3601, -71.0589);
    addLocation(&navigator, "Cafe", 51.5074, -0.1278);

    char command[20];
    int locationIndex;

    while (1) {
        printf("\nEnter a command (view, go <index>, exit): ");
        fgets(command, sizeof(command), stdin);
        
        if (strncmp(command, "view", 4) == 0) {
            displayLocations(&navigator);
        } else if (sscanf(command, "go %d", &locationIndex) == 1) {
            navigateTo(&navigator, locationIndex - 1); // Convert to 0-based index
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting GPS Navigation Simulator. Safe travels!\n");
            break;
        } else {
            printf("Error: Unknown command!\n");
        }
    }

    return 0;
}