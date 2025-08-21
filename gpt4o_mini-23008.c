//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define LOCATION_NAME_LEN 50

typedef struct {
    char name[LOCATION_NAME_LEN];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigation;

void initializeNavigation(GPSNavigation* nav) {
    nav->count = 0;
}

void addLocation(GPSNavigation* nav, const char* name, float latitude, float longitude) {
    if (nav->count < MAX_LOCATIONS) {
        strncpy(nav->locations[nav->count].name, name, LOCATION_NAME_LEN - 1);
        nav->locations[nav->count].name[LOCATION_NAME_LEN - 1] = '\0'; // Ensure null-termination
        nav->locations[nav->count].latitude = latitude;
        nav->locations[nav->count].longitude = longitude;
        nav->count++;
    } else {
        printf("Error: Maximum number of locations reached.\n");
    }
}

void showLocations(const GPSNavigation* nav) {
    printf("Available Locations:\n");
    for (int i = 0; i < nav->count; i++) {
        printf("%d. %s: (%.6f, %.6f)\n", i + 1, nav->locations[i].name, nav->locations[i].latitude, nav->locations[i].longitude);
    }
}

float calculateDistance(float lat1, float lon1, float lat2, float lon2) {
    const float R = 6371.0; // Radius of Earth in kilometers
    float dLat = (lat2 - lat1) * (3.14159 / 180.0);
    float dLon = (lon2 - lon1) * (3.14159 / 180.0);
    lat1 *= (3.14159 / 180.0);
    lat2 *= (3.14159 / 180.0);

    float a = sin(dLat/2) * sin(dLat/2) +
              cos(lat1) * cos(lat2) *
              sin(dLon/2) * sin(dLon/2);
    float c = 2 * atan2(sqrt(a), sqrt(1-a));
    return R * c; // Distance in kilometers
}

void navigateToLocation(GPSNavigation* nav, int index) {
    if (index < 0 || index >= nav->count) {
        printf("Error: Invalid location index.\n");
        return;
    }
    printf("Navigating to %s...\n", nav->locations[index].name);
}

int main() {
    GPSNavigation nav;
    initializeNavigation(&nav);
    
    addLocation(&nav, "Home", 37.7749, -122.4194);
    addLocation(&nav, "Work", 37.7749, -122.4294);
    addLocation(&nav, "Park", 37.7849, -122.4094);
    addLocation(&nav, "Mall", 37.7649, -122.4194);

    showLocations(&nav);
    
    float distance = calculateDistance(nav.locations[0].latitude, nav.locations[0].longitude,
                                       nav.locations[1].latitude, nav.locations[1].longitude);
    
    printf("Distance from %s to %s: %.2f km\n", nav.locations[0].name, nav.locations[1].name, distance);
    
    int choice;
    printf("Choose a location index to navigate (1 to %d): ", nav.count);
    scanf("%d", &choice);
    
    navigateToLocation(&nav, choice - 1);

    return 0;
}