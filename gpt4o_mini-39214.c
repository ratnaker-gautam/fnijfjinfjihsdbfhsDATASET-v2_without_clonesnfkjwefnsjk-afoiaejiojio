//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigator;

// Function to initialize the GPS navigator
void initNavigator(GPSNavigator* navigator) {
    navigator->count = 0;
}

// Function to add a location to the navigator
void addLocation(GPSNavigator* navigator, const char* name, double latitude, double longitude) {
    if (navigator->count < MAX_LOCATIONS) {
        strncpy(navigator->locations[navigator->count].name, name, MAX_NAME_LEN);
        navigator->locations[navigator->count].latitude = latitude;
        navigator->locations[navigator->count].longitude = longitude;
        navigator->count++;
    } else {
        printf("Location limit reached!\n");
    }
}

// Function to calculate distance between two coordinates using Haversine formula
double haversine(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Radius of Earth in kilometers
    double dlat = (lat2 - lat1) * M_PI / 180.0;
    double dlon = (lon2 - lon1) * M_PI / 180.0;

    double a = sin(dlat/2) * sin(dlat/2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(dlon/2) * sin(dlon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c; // Distance in kilometers
}

// Function to find the nearest location to a given latitude and longitude
void findNearestLocation(GPSNavigator* navigator, double latitude, double longitude) {
    if (navigator->count == 0) {
        printf("No locations available!\n");
        return;
    }

    double minDistance = -1;
    int nearestIndex = -1;

    for (int i = 0; i < navigator->count; i++) {
        double distance = haversine(latitude, longitude, navigator->locations[i].latitude, navigator->locations[i].longitude);
        if (minDistance < 0 || distance < minDistance) {
            minDistance = distance;
            nearestIndex = i;
        }
    }

    printf("Nearest Location: %s, Distance: %.2f km\n", navigator->locations[nearestIndex].name, minDistance);
}

// Function to display all locations
void displayLocations(GPSNavigator* navigator) {
    if (navigator->count == 0) {
        printf("No locations available!\n");
        return;
    }

    printf("Available Locations:\n");
    for (int i = 0; i < navigator->count; i++) {
        printf("%s: Latitude %.6f, Longitude %.6f\n", navigator->locations[i].name, navigator->locations[i].latitude, navigator->locations[i].longitude);
    }
}

// Main function
int main() {
    GPSNavigator navigator;
    initNavigator(&navigator);

    // Add some locations
    addLocation(&navigator, "Home", 12.9715987, 77.594566);
    addLocation(&navigator, "Office", 12.935222, 77.624771);
    addLocation(&navigator, "Park", 12.927923, 77.627931);
    addLocation(&navigator, "Mall", 12.935635, 77.610141);

    // Display all locations
    displayLocations(&navigator);

    // Find nearest location to current position
    double myLatitude = 12.925000;
    double myLongitude = 77.615000;
    printf("Current Position: Latitude %.6f, Longitude %.6f\n", myLatitude, myLongitude);
    findNearestLocation(&navigator, myLatitude, myLongitude);

    return 0;
}