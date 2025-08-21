//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0 // Radius of the Earth in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigation;

void initNavigation(GPSNavigation* nav) {
    nav->count = 0;
    printf("GPS Navigation System Initialized.\n");
}

void addLocation(GPSNavigation* nav, const char* name, double lat, double lon) {
    if (nav->count < MAX_LOCATIONS) {
        strncpy(nav->locations[nav->count].name, name, 50);
        nav->locations[nav->count].latitude = lat;
        nav->locations[nav->count].longitude = lon;
        nav->count++;
        printf("Added location: %s (lat: %.6f, lon: %.6f)\n", name, lat, lon);
    } else {
        printf("Maximum number of locations reached.\n");
    }
}

double toRadians(double degree) {
    return degree * (M_PI / 180.0);
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = toRadians(lat2 - lat1);
    double dLon = toRadians(lon2 - lon1);

    lat1 = toRadians(lat1);
    lat2 = toRadians(lat2);

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return EARTH_RADIUS * c; // Distance in kilometers
}

void findNearestLocation(GPSNavigation* nav, double userLat, double userLon) {
    if (nav->count == 0) {
        printf("No locations available to search.\n");
        return;
    }
    
    double minDistance = -1;
    int nearestIndex = -1;

    for (int i = 0; i < nav->count; i++) {
        double distance = calculateDistance(userLat, userLon, nav->locations[i].latitude, nav->locations[i].longitude);
        if (minDistance < 0 || distance < minDistance) {
            minDistance = distance;
            nearestIndex = i;
        }
    }

    printf("The nearest location is: %s (Distance: %.2f km)\n", nav->locations[nearestIndex].name, minDistance);
}

void printAllLocations(GPSNavigation* nav) {
    if (nav->count == 0) {
        printf("No locations available.\n");
        return;
    }
    
    printf("List of locations:\n");
    for (int i = 0; i < nav->count; i++) {
        printf("%d: %s (lat: %.6f, lon: %.6f)\n", i + 1, nav->locations[i].name, nav->locations[i].latitude, nav->locations[i].longitude);
    }
}

int main() {
    GPSNavigation nav;
    initNavigation(&nav);

    addLocation(&nav, "Location A", 37.7749, -122.4194); // San Francisco
    addLocation(&nav, "Location B", 34.0522, -118.2437); // Los Angeles
    addLocation(&nav, "Location C", 40.7128, -74.0060);  // New York
    
    printAllLocations(&nav);

    double userLat, userLon;
    printf("Enter your current location (latitude and longitude): \n");
    scanf("%lf %lf", &userLat, &userLon);
    
    findNearestLocation(&nav, userLat, userLon);
    
    return 0;
}