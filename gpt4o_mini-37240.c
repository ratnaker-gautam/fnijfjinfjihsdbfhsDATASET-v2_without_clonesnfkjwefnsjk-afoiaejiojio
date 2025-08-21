//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOCATIONS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPS;

void initializeGPS(GPS* gps) {
    gps->count = 0;
}

void addLocation(GPS* gps, const char* name, double lat, double lon) {
    if (gps->count < MAX_LOCATIONS) {
        strncpy(gps->locations[gps->count].name, name, NAME_LENGTH);
        gps->locations[gps->count].latitude = lat;
        gps->locations[gps->count].longitude = lon;
        gps->count++;
    } else {
        printf("Error: Maximum locations reached!\n");
    }
}

void displayLocations(const GPS* gps) {
    printf("Available locations:\n");
    for (int i = 0; i < gps->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i+1, gps->locations[i].name, gps->locations[i].latitude, gps->locations[i].longitude);
    }
}

void calculateDistance(double lat1, double lon1, double lat2, double lon2, double* distance) {
    const double R = 6371.0; // Radius of Earth in kilometers
    double dLat = (lat2 - lat1) * (3.1415926535 / 180.0);
    double dLon = (lon2 - lon1) * (3.1415926535 / 180.0);

    lat1 = lat1 * (3.1415926535 / 180.0);
    lat2 = lat2 * (3.1415926535 / 180.0);

    double a = sin(dLat/2) * sin(dLat/2) + cos(lat1) * cos(lat2) * sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    *distance = R * c;
}

void navigate(GPS* gps) {
    int start, end;
    double distance;

    displayLocations(gps);
    
    printf("Select starting location (1 to %d): ", gps->count);
    scanf("%d", &start);
    printf("Select destination location (1 to %d): ", gps->count);
    scanf("%d", &end);

    if (start < 1 || start > gps->count || end < 1 || end > gps->count) {
        printf("Invalid selection!\n");
        return;
    }

    calculateDistance(gps->locations[start - 1].latitude, gps->locations[start - 1].longitude,
                      gps->locations[end - 1].latitude, gps->locations[end - 1].longitude, &distance);

    printf("Distance from %s to %s: %.2f km\n", gps->locations[start - 1].name, gps->locations[end - 1].name, distance);
}

int main() {
    GPS gps;

    initializeGPS(&gps);
    
    addLocation(&gps, "Home", 37.7749, -122.4194);
    addLocation(&gps, "Work", 37.7849, -122.4294);
    addLocation(&gps, "Park", 37.7649, -122.4394);
    addLocation(&gps, "Store", 37.7549, -122.4094);

    // Simulate navigation
    printf("Welcome to the GPS Navigation Simulation!\n");
    navigate(&gps);

    return 0;
}