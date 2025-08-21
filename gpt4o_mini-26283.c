//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int locationCount;
} GPSNavigation;

void initNavigation(GPSNavigation *gps) {
    gps->locationCount = 0;
}

void addLocation(GPSNavigation *gps, const char *name, double latitude, double longitude) {
    if (gps->locationCount == MAX_LOCATIONS) {
        printf("Warning: Maximum number of locations reached! Can't add %s\n", name);
        return;
    }
    strcpy(gps->locations[gps->locationCount].name, name);
    gps->locations[gps->locationCount].latitude = latitude;
    gps->locations[gps->locationCount].longitude = longitude;
    gps->locationCount++;
}

void toRadians(double *degree) {
    *degree = *degree * (M_PI / 180.0);
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    toRadians(&lat1);
    toRadians(&lon1);
    toRadians(&lat2);
    toRadians(&lon2);

    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c; // Distance in kilometers
}

void displayLocations(GPSNavigation *gps) {
    printf("Stored Locations:\n");
    for (int i = 0; i < gps->locationCount; i++) {
        printf("%s: (%.6f, %.6f)\n", gps->locations[i].name, gps->locations[i].latitude, gps->locations[i].longitude);
    }
}

void findNearestLocation(GPSNavigation *gps, double currentLat, double currentLon) {
    double minDistance = -1;
    Location *nearestLocation = NULL;

    for (int i = 0; i < gps->locationCount; i++) {
        double distance = calculateDistance(currentLat, currentLon, gps->locations[i].latitude, gps->locations[i].longitude);
        if (minDistance == -1 || distance < minDistance) {
            minDistance = distance;
            nearestLocation = &(gps->locations[i]);
        }
    }

    if (nearestLocation != NULL) {
        printf("The nearest location is %s, which is %.2f km away.\n", nearestLocation->name, minDistance);
    } else {
        printf("No locations available. Are you being followed?\n");
    }
}

void paranoidMode(GPSNavigation *gps) {
    printf("Warning: Paranoia mode enabled. Check surroundings frequently!\n");
    while (1) {
        sleep(5);
        printf("Did you notice anything unusual? Could be anyone or anything.\n");
    }
}

int main() {
    GPSNavigation gps;
    initNavigation(&gps);

    addLocation(&gps, "Home Base", 37.7749, -122.4194);
    addLocation(&gps, "Danger Zone", 34.0522, -118.2437);
    addLocation(&gps, "Safe House", 40.7128, -74.0060);

    double currentLat, currentLon;

    printf("Enter your current latitude: ");
    scanf("%lf", &currentLat);
    printf("Enter your current longitude: ");
    scanf("%lf", &currentLon);
    
    displayLocations(&gps);
    findNearestLocation(&gps, currentLat, currentLon);

    printf("Activating paranoid mode...\n");
    paranoidMode(&gps);

    return 0;
}