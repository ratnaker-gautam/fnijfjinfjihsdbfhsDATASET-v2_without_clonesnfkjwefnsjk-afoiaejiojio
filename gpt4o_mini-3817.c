//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50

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
    navigator->count = 0;
}

void addLocation(GPSNavigator *navigator, const char *name, double latitude, double longitude) {
    if (navigator->count < MAX_LOCATIONS) {
        strncpy(navigator->locations[navigator->count].name, name, MAX_NAME_LENGTH);
        navigator->locations[navigator->count].latitude = latitude;
        navigator->locations[navigator->count].longitude = longitude;
        navigator->count++;
    } else {
        printf("Cannot add more locations, maximum limit reached.\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Earth radius in kilometers
    double dlat = (lat2 - lat1) * 3.141592653589793 / 180.0;
    double dlon = (lon2 - lon1) * 3.141592653589793 / 180.0;
    
    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1 * 3.141592653589793 / 180.0) * cos(lat2 * 3.141592653589793 / 180.0) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return R * c; // Distance in kilometers
}

void navigateTo(GPSNavigator *navigator, const char *startLocation, const char *destination) {
    Location *start = NULL;
    Location *end = NULL;

    for (int i = 0; i < navigator->count; i++) {
        if (strcmp(navigator->locations[i].name, startLocation) == 0) {
            start = &navigator->locations[i];
        }
        if (strcmp(navigator->locations[i].name, destination) == 0) {
            end = &navigator->locations[i];
        }
    }

    if (start && end) {
        double distance = calculateDistance(start->latitude, start->longitude, end->latitude, end->longitude);
        printf("Navigating from %s to %s.\n", start->name, end->name);
        printf("Distance: %.2f km\n", distance);
    } else {
        printf("One or both of the locations were not found.\n");
    }
}

void displayLocations(GPSNavigator *navigator) {
    printf("Stored Locations:\n");
    for (int i = 0; i < navigator->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1,
               navigator->locations[i].name, 
               navigator->locations[i].latitude, 
               navigator->locations[i].longitude);
    }
}

int main() {
    GPSNavigator navigator;
    initializeNavigator(&navigator);

    addLocation(&navigator, "Home", 37.7749, -122.4194);
    addLocation(&navigator, "Work", 37.7888, -122.4016);
    addLocation(&navigator, "Park", 37.7749, -122.4313);
    addLocation(&navigator, "Store", 37.7801, -122.4258);

    displayLocations(&navigator);

    navigateTo(&navigator, "Home", "Work");
    navigateTo(&navigator, "Park", "Store");
    navigateTo(&navigator, "Home", "Unknown");

    return 0;
}