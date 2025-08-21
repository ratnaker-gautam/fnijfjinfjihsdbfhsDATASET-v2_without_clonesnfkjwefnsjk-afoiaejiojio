//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

#define MAX_LOCATIONS 10
#define EARTH_RADIUS 6371 // Earth radius in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int locationCount;
} GPSNavigator;

// Function prototypes
void addLocation(GPSNavigator *navigator, const char *name, double latitude, double longitude);
int findLocationIndex(GPSNavigator *navigator, const char *name);
void calculateDistance(double lat1, double lon1, double lat2, double lon2, double *distance);
void navigate(GPSNavigator *navigator, const char *start, const char *destination);
void printMenu();

int main() {
    GPSNavigator navigator;
    navigator.locationCount = 0;

    addLocation(&navigator, "Home", 40.7128, -74.0060);  // New York City
    addLocation(&navigator, "School", 40.7306, -73.9352); // Bronx
    addLocation(&navigator, "Office", 40.748817, -73.985428); // Midtown Manhattan
    addLocation(&navigator, "Park", 40.7831, -73.9712); // Central Park
    addLocation(&navigator, "Museum", 40.7794, -73.9632); // Natural History Museum

    char start[50], destination[50];
    int choice;

    while (1) {
        printMenu();
        printf("Choose an option (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter starting location: ");
                scanf("%s", start);
                printf("Enter destination location: ");
                scanf("%s", destination);
                navigate(&navigator, start, destination);
                break;
            case 2:
                printf("Exiting GPS Navigation simulation.\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}

void addLocation(GPSNavigator *navigator, const char *name, double latitude, double longitude) {
    if (navigator->locationCount < MAX_LOCATIONS) {
        strcpy(navigator->locations[navigator->locationCount].name, name);
        navigator->locations[navigator->locationCount].latitude = latitude;
        navigator->locations[navigator->locationCount].longitude = longitude;
        navigator->locationCount++;
        printf("Added location: %s\n", name);
    } else {
        printf("Cannot add more locations, reached maximum limit.\n");
    }
}

int findLocationIndex(GPSNavigator *navigator, const char *name) {
    for (int i = 0; i < navigator->locationCount; i++) {
        if (strcmp(navigator->locations[i].name, name) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

void calculateDistance(double lat1, double lon1, double lat2, double lon2, double *distance) {
    double dLat = (lat2 - lat1) * (M_PI / 180.0);
    double dLon = (lon2 - lon1) * (M_PI / 180.0);

    lat1 *= (M_PI / 180.0);
    lat2 *= (M_PI / 180.0);

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    *distance = EARTH_RADIUS * c; // Distance in kilometers
}

void navigate(GPSNavigator *navigator, const char *start, const char *destination) {
    int startIndex = findLocationIndex(navigator, start);
    int destinationIndex = findLocationIndex(navigator, destination);

    if (startIndex == -1) {
        printf("Starting location '%s' not found!\n", start);
        return;
    }
    if (destinationIndex == -1) {
        printf("Destination location '%s' not found!\n", destination);
        return;
    }

    double distance;
    calculateDistance(navigator->locations[startIndex].latitude,
                     navigator->locations[startIndex].longitude,
                     navigator->locations[destinationIndex].latitude,
                     navigator->locations[destinationIndex].longitude,
                     &distance);

    printf("Navigating from %s to %s...\n", start, destination);
    printf("Estimated distance: %.2f km\n", distance);
    sleep(2); // Simulate navigation time
    printf("Arrived at %s!\n", destination);
}

void printMenu() {
    printf("\n=== GPS Navigation Simulation ===\n");
    printf("1. Navigate between locations\n");
    printf("2. Exit\n");
}