//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LOCATIONS 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int locationCount;
} GPSNavigator;

void initializeNavigator(GPSNavigator *navigator) {
    navigator->locationCount = 0;
}

void addLocation(GPSNavigator *navigator, const char *name, float latitude, float longitude) {
    if (navigator->locationCount < MAX_LOCATIONS) {
        strncpy(navigator->locations[navigator->locationCount].name, name, MAX_NAME_LENGTH);
        navigator->locations[navigator->locationCount].latitude = latitude;
        navigator->locations[navigator->locationCount].longitude = longitude;
        navigator->locationCount++;
    } else {
        printf("Cannot add more locations. Maximum limit reached!\n");
    }
}

void printLocations(GPSNavigator *navigator) {
    printf("Available Locations:\n");
    for (int i = 0; i < navigator->locationCount; i++) {
        printf("%d. %s at (%.4f, %.4f)\n", i+1, navigator->locations[i].name, navigator->locations[i].latitude, navigator->locations[i].longitude);
    }
}

void simulateJourney(Location startLocation, Location destination) {
    printf("\nStarting your journey from %s to %s...\n", startLocation.name, destination.name);
    printf("Traveling...\n");

    for (int i = 0; i <= 100; i += 20) {
        printf("Progress: %d%%\n", i);
        sleep(1);  // Simulate time taken to travel
    }

    printf("You have arrived at %s! Enjoy your stay!\n", destination.name);
}

int main() {
    GPSNavigator navigator;
    initializeNavigator(&navigator);

    // Let's add some locations
    addLocation(&navigator, "Home", 12.3456, 78.9101);
    addLocation(&navigator, "Office", 23.4567, 89.0123);
    addLocation(&navigator, "Park", 34.5678, 90.1234);
    addLocation(&navigator, "Mall", 45.6789, 12.3456);
    addLocation(&navigator, "Airport", 56.7890, 23.4567);

    printLocations(&navigator);

    int startIndex, destinationIndex;
    printf("Choose a starting location (1 - %d): ", navigator.locationCount);
    scanf("%d", &startIndex);
    printf("Choose a destination (1 - %d): ", navigator.locationCount);
    scanf("%d", &destinationIndex);

    if (startIndex < 1 || startIndex > navigator.locationCount || destinationIndex < 1 || destinationIndex > navigator.locationCount) {
        printf("Invalid selection! Please run the program again and choose valid options.\n");
        return 1;
    }

    Location startLocation = navigator.locations[startIndex - 1];
    Location destination = navigator.locations[destinationIndex - 1];

    simulateJourney(startLocation, destination);

    return 0;
}