//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int locationCount;
} GPSNavigator;

void initializeNavigator(GPSNavigator *navigator) {
    navigator->locationCount = 0;
}

void addLocation(GPSNavigator *navigator, const char *name, double latitude, double longitude) {
    if (navigator->locationCount < MAX_LOCATIONS) {
        strncpy(navigator->locations[navigator->locationCount].name, name, MAX_NAME_LENGTH);
        navigator->locations[navigator->locationCount].latitude = latitude;
        navigator->locations[navigator->locationCount].longitude = longitude;
        navigator->locationCount++;
        printf("Added location: %s\n", name);
    } else {
        printf("Location limit reached.\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371; // Earth radius in kilometers
    double latDiff = (lat2 - lat1) * M_PI / 180.0;
    double lonDiff = (lon2 - lon1) * M_PI / 180.0;
    
    double a = sin(latDiff / 2) * sin(latDiff / 2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(lonDiff / 2) * sin(lonDiff / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return R * c;  // distance in kilometers
}

void navigateToLocation(GPSNavigator *navigator, const char *destinationName) {
    int found = 0;
    for (int i = 0; i < navigator->locationCount; i++) {
        if (strcmp(navigator->locations[i].name, destinationName) == 0) {
            printf("Navigating to: %s (Lat: %.6f, Lon: %.6f)\n",
                   navigator->locations[i].name,
                   navigator->locations[i].latitude,
                   navigator->locations[i].longitude);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Location \"%s\" not found in the database.\n", destinationName);
    }
}

void listLocations(GPSNavigator *navigator) {
    printf("Available Locations:\n");
    for (int i = 0; i < navigator->locationCount; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n",
               i + 1,
               navigator->locations[i].name,
               navigator->locations[i].latitude,
               navigator->locations[i].longitude);
    }
}

int main() {
    GPSNavigator navigator;
    initializeNavigator(&navigator);

    // Adding sample locations
    addLocation(&navigator, "Home", 37.7749, -122.4194);
    addLocation(&navigator, "Office", 37.7740, -122.4192);
    addLocation(&navigator, "Park", 37.7599, -122.4148);
    addLocation(&navigator, "Mall", 37.7840, -122.4012);

    int choice;
    char destination[MAX_NAME_LENGTH];

    while (1) {
        printf("\nGPS Navigation System\n");
        printf("1. List Locations\n");
        printf("2. Navigate to Location\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                listLocations(&navigator);
                break;
            case 2:
                printf("Enter location name to navigate: ");
                scanf("%s", destination);
                navigateToLocation(&navigator, destination);
                break;
            case 3:
                printf("Exiting GPS Navigation System.\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}