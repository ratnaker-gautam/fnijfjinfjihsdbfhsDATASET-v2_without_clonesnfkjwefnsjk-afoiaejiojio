//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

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
} GPSNavigation;

void initializeGPS(GPSNavigation *gps) {
    gps->count = 0;
}

void addLocation(GPSNavigation *gps, const char *name, double latitude, double longitude) {
    if (gps->count < MAX_LOCATIONS) {
        strncpy(gps->locations[gps->count].name, name, MAX_NAME_LENGTH - 1);
        gps->locations[gps->count].latitude = latitude;
        gps->locations[gps->count].longitude = longitude;
        gps->count++;
    } else {
        printf("Location storage full!\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Earth radius in kilometers
    double latDiff = (lat2 - lat1) * M_PI / 180.0;
    double lonDiff = (lon2 - lon1) * M_PI / 180.0;
    
    double a = sin(latDiff / 2) * sin(latDiff / 2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(lonDiff / 2) * sin(lonDiff / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c;
}

void findClosestLocation(GPSNavigation *gps, double userLat, double userLon) {
    if (gps->count == 0) {
        printf("No locations stored.\n");
        return;
    }

    int closestIndex = -1;
    double closestDistance = -1;

    for (int i = 0; i < gps->count; i++) {
        double distance = calculateDistance(userLat, userLon, gps->locations[i].latitude, gps->locations[i].longitude);
        if (closestDistance == -1 || distance < closestDistance) {
            closestDistance = distance;
            closestIndex = i;
        }
    }

    if (closestIndex != -1) {
        printf("Closest Location: %s, Distance: %.2f km\n",
               gps->locations[closestIndex].name, closestDistance);
    }
}

void displayLocations(GPSNavigation *gps) {
    if (gps->count == 0) {
        printf("No locations stored.\n");
        return;
    }

    printf("Stored Locations:\n");
    for (int i = 0; i < gps->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1,
               gps->locations[i].name,
               gps->locations[i].latitude,
               gps->locations[i].longitude);
    }
}

void loadLocationsFromFile(GPSNavigation *gps, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("File not found: %s\n", filename);
        return;
    }
    
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        char name[MAX_NAME_LENGTH];
        double latitude, longitude;

        if (sscanf(buffer, "%49[^,],%lf,%lf", name, &latitude, &longitude) != 3) {
            printf("Invalid format in file: %s\n", buffer);
            continue;
        }
        
        addLocation(gps, name, latitude, longitude);
    }
    
    fclose(file);
}

int main() {
    GPSNavigation gps;
    initializeGPS(&gps);

    addLocation(&gps, "Home", 40.748817, -73.985428);
    addLocation(&gps, "Work", 40.757978, -73.985542);
    addLocation(&gps, "Park", 40.785091, -73.968285);

    double userLat = 40.730610;
    double userLon = -73.935242;

    printf("User Location: (Lat: %.6f, Lon: %.6f)\n", userLat, userLon);

    findClosestLocation(&gps, userLat, userLon);
    displayLocations(&gps);

    loadLocationsFromFile(&gps, "locations.txt");

    return 0;
}