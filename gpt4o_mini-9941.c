//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50
#define PI 3.14159265358979323846

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPS;

void initGPS(GPS *gps) {
    gps->count = 0;
}

void addLocation(GPS *gps, const char *name, double latitude, double longitude) {
    if (gps->count < MAX_LOCATIONS) {
        strncpy(gps->locations[gps->count].name, name, MAX_NAME_LENGTH);
        gps->locations[gps->count].latitude = latitude;
        gps->locations[gps->count].longitude = longitude;
        gps->count++;
    } else {
        printf("Location storage full, cannot add more locations.\n");
    }
}

double toRadians(double degrees) {
    return degrees * (PI / 180);
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    double dLat = toRadians(lat2 - lat1);
    double dLon = toRadians(lon2 - lon1);
    lat1 = toRadians(lat1);
    lat2 = toRadians(lat2);
    
    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return 6371 * c; // Radius of Earth in kilometers
}

void displayLocations(GPS *gps) {
    printf("Available Locations:\n");
    for (int i = 0; i < gps->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", 
               i + 1, gps->locations[i].name, 
               gps->locations[i].latitude, 
               gps->locations[i].longitude);
    }
}

Location getLocationByIndex(GPS *gps, int index) {
    if (index >= 0 && index < gps->count) {
        return gps->locations[index];
    } else {
        printf("Invalid location index.\n");
        exit(EXIT_FAILURE);
    }
}

void findNearestLocation(GPS *gps, double latitude, double longitude) {
    double minDistance = -1;
    Location nearestLocation;

    for (int i = 0; i < gps->count; i++) {
        double distance = haversine(latitude, longitude, 
                                     gps->locations[i].latitude, 
                                     gps->locations[i].longitude);
        if (minDistance == -1 || distance < minDistance) {
            minDistance = distance;
            nearestLocation = gps->locations[i];
        }
    }

    printf("Nearest Location: %s (Distance: %.2f km)\n", 
           nearestLocation.name, minDistance);
}

int main() {
    GPS gps;
    initGPS(&gps);

    addLocation(&gps, "Library", 40.712776, -74.005974);
    addLocation(&gps, "Coffee Shop", 40.713776, -74.015974);
    addLocation(&gps, "Park", 40.712000, -74.006000);
    addLocation(&gps, "Museum", 40.712500, -74.013000);
    addLocation(&gps, "Restaurant", 40.711500, -74.012500);

    displayLocations(&gps);
    
    double userLat, userLon;

    printf("Enter your Latitude: ");
    scanf("%lf", &userLat);
    printf("Enter your Longitude: ");
    scanf("%lf", &userLon);

    findNearestLocation(&gps, userLat, userLon);
    
    return 0;
}