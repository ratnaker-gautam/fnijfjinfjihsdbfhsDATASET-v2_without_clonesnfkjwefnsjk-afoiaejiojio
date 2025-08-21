//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define LOCATION_NAME_SIZE 50

typedef struct {
    char name[LOCATION_NAME_SIZE];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int locationCount;
} GPSNavigationSystem;

void initGPS(GPSNavigationSystem *gps) {
    gps->locationCount = 0;
}

void addLocation(GPSNavigationSystem *gps, const char *name, float latitude, float longitude) {
    if (gps->locationCount < MAX_LOCATIONS) {
        strncpy(gps->locations[gps->locationCount].name, name, LOCATION_NAME_SIZE);
        gps->locations[gps->locationCount].latitude = latitude;
        gps->locations[gps->locationCount].longitude = longitude;
        gps->locationCount++;
    } else {
        printf("Cannot add more locations. Maximum limit reached.\n");
    }
}

float calculateDistance(float lat1, float lon1, float lat2, float lon2) {
    // Haversine formula for calculating distance between two points on the Earth
    const float R = 6371.0; // Radius of Earth in kilometers
    float dLat = (lat2 - lat1) * (3.14159265359 / 180);
    float dLon = (lon2 - lon1) * (3.14159265359 / 180);

    float a = sin(dLat / 2) * sin(dLat / 2) +
              cos(lat1 * (3.14159265359 / 180)) * cos(lat2 * (3.14159265359 / 180)) *
              sin(dLon / 2) * sin(dLon / 2);
    float c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c; // Distance in kilometers
}

void navigate(GPSNavigationSystem *gps, const char *startLocationName, const char *destinationName) {
    Location *startLocation = NULL;
    Location *destinationLocation = NULL;

    for (int i = 0; i < gps->locationCount; i++) {
        if (strcmp(gps->locations[i].name, startLocationName) == 0) {
            startLocation = &gps->locations[i];
        }
        if (strcmp(gps->locations[i].name, destinationName) == 0) {
            destinationLocation = &gps->locations[i];
        }
    }

    if (startLocation && destinationLocation) {
        float distance = calculateDistance(startLocation->latitude, startLocation->longitude,
                                            destinationLocation->latitude, destinationLocation->longitude);
        printf("Navigating from %s to %s...\n", startLocation->name, destinationLocation->name);
        printf("Distance: %.2f km\n", distance);
    } else {
        printf("Error: Start or destination location not found.\n");
    }
}

void displayLocations(GPSNavigationSystem *gps) {
    printf("Available Locations:\n");
    for (int i = 0; i < gps->locationCount; i++) {
        printf(" - %s (Latitude: %.2f, Longitude: %.2f)\n", gps->locations[i].name, gps->locations[i].latitude, gps->locations[i].longitude);
    }
}

int main() {
    GPSNavigationSystem gps;
    initGPS(&gps);
    
    addLocation(&gps, "Home", 48.8588443, 2.2943506);
    addLocation(&gps, "Work", 48.883833, 2.336797);
    addLocation(&gps, "Park", 48.872372, 2.307199);
    
    displayLocations(&gps);
    
    char startLocation[LOCATION_NAME_SIZE];
    char destinationLocation[LOCATION_NAME_SIZE];
    
    printf("Enter start location: ");
    fgets(startLocation, sizeof(startLocation), stdin);
    startLocation[strcspn(startLocation, "\n")] = '\0';  // Remove the newline character
    
    printf("Enter destination location: ");
    fgets(destinationLocation, sizeof(destinationLocation), stdin);
    destinationLocation[strcspn(destinationLocation, "\n")] = '\0';  // Remove the newline character
    
    navigate(&gps, startLocation, destinationLocation);
    
    return 0;
}