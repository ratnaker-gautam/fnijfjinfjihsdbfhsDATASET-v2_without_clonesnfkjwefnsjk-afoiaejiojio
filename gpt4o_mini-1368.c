//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

#define MAX_LOCATIONS 50
#define MAX_NAME_LENGTH 100
#define EARTH_RADIUS 6371.0 // Earth radius in kilometers

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSData;

void initializeGPSData(GPSData* gpsData) {
    gpsData->count = 0;
}

void addLocation(GPSData* gpsData, const char* name, double latitude, double longitude) {
    if (gpsData->count < MAX_LOCATIONS) {
        strncpy(gpsData->locations[gpsData->count].name, name, MAX_NAME_LENGTH);
        gpsData->locations[gpsData->count].latitude = latitude;
        gpsData->locations[gpsData->count].longitude = longitude;
        gpsData->count++;
    } else {
        printf("Location database is full!\n");
    }
}

double toRadians(double degree) {
    return degree * (M_PI / 180.0);
}

double calculateDistance(Location loc1, Location loc2) {
    double lat1 = toRadians(loc1.latitude);
    double lat2 = toRadians(loc2.latitude);
    double dlat = toRadians(loc2.latitude - loc1.latitude);
    double dlon = toRadians(loc2.longitude - loc1.longitude);

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c; // Distance in kilometers
}

void findClosestLocation(GPSData* gpsData, double latitude, double longitude) {
    if (gpsData->count == 0) {
        printf("No locations in database.\n");
        return;
    }

    Location userLocation = {"User Location", latitude, longitude};
    double closestDistance = calculateDistance(userLocation, gpsData->locations[0]);
    Location closestLocation = gpsData->locations[0];

    for (int i = 1; i < gpsData->count; i++) {
        double distance = calculateDistance(userLocation, gpsData->locations[i]);
        if (distance < closestDistance) {
            closestDistance = distance;
            closestLocation = gpsData->locations[i];
        }
    }

    printf("Closest location to you is: %s, Distance: %.2f km\n",
           closestLocation.name, closestDistance);
}

void printLocations(GPSData* gpsData) {
    printf("Stored Locations:\n");
    for (int i = 0; i < gpsData->count; i++) {
        printf("%s: Latitude: %.6f, Longitude: %.6f\n",
               gpsData->locations[i].name,
               gpsData->locations[i].latitude,
               gpsData->locations[i].longitude);
    }
}

int main() {
    GPSData gpsData;
    initializeGPSData(&gpsData);

    // Adding some locations to the GPS data
    addLocation(&gpsData, "Location A", 34.0522, -118.2437); // Los Angeles
    addLocation(&gpsData, "Location B", 40.7128, -74.0060);  // New York
    addLocation(&gpsData, "Location C", 51.5074, -0.1278);   // London
    addLocation(&gpsData, "Location D", 35.6895, 139.6917);  // Tokyo

    // User's current location (latitude, longitude)
    double userLatitude = 36.7783; // Approx. near Los Angeles
    double userLongitude = -119.4179;

    printLocations(&gpsData);
    findClosestLocation(&gpsData, userLatitude, userLongitude);

    // Simulating some delay for readability
    printf("Calculating closest location...\n");
    sleep(2);
    
    return 0;
}