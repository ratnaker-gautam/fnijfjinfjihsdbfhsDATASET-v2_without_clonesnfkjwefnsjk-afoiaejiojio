//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0 // in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSData;

// Function prototypes
void initializeGPSData(GPSData *gpsData);
void addLocation(GPSData *gpsData, const char *name, double latitude, double longitude);
double calculateDistance(double lat1, double lon1, double lat2, double lon2);
void displayNearbyLocations(GPSData *gpsData, double latitude, double longitude, double radius);

int main() {
    GPSData gpsData;
    initializeGPSData(&gpsData);

    addLocation(&gpsData, "Location A", 34.0522, -118.2437); // Los Angeles
    addLocation(&gpsData, "Location B", 36.1699, -115.1398); // Las Vegas
    addLocation(&gpsData, "Location C", 40.7128, -74.0060);  // New York City
    addLocation(&gpsData, "Location D", 37.7749, -122.4194); // San Francisco

    double userLatitude = 34.0522; // User's Latitude (example)
    double userLongitude = -118.2437; // User's Longitude (example)
    double radius = 500.0; // Radius in kilometers

    printf("Finding locations within %.2f km of user's location...\n", radius);
    displayNearbyLocations(&gpsData, userLatitude, userLongitude, radius);

    return 0;
}

void initializeGPSData(GPSData *gpsData) {
    gpsData->count = 0;
}

void addLocation(GPSData *gpsData, const char *name, double latitude, double longitude) {
    if (gpsData->count < MAX_LOCATIONS) {
        strncpy(gpsData->locations[gpsData->count].name, name, sizeof(gpsData->locations[gpsData->count].name) - 1);
        gpsData->locations[gpsData->count].name[sizeof(gpsData->locations[gpsData->count].name) - 1] = '\0'; // Ensure null termination
        gpsData->locations[gpsData->count].latitude = latitude;
        gpsData->locations[gpsData->count].longitude = longitude;
        gpsData->count++;
    } else {
        printf("Maximum number of locations reached!\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = (lat2 - lat1) * (M_PI / 180.0);
    double dLon = (lon2 - lon1) * (M_PI / 180.0);
    lat1 = lat1 * (M_PI / 180.0);
    lat2 = lat2 * (M_PI / 180.0);

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));

    return EARTH_RADIUS * c; // distance in kilometers
}

void displayNearbyLocations(GPSData *gpsData, double latitude, double longitude, double radius) {
    for (int i = 0; i < gpsData->count; i++) {
        double distance = calculateDistance(latitude, longitude,
                                            gpsData->locations[i].latitude,
                                            gpsData->locations[i].longitude);
        if (distance <= radius) {
            printf("Nearby Location: %s (Distance: %.2f km)\n",
                   gpsData->locations[i].name, distance);
        }
    }
}