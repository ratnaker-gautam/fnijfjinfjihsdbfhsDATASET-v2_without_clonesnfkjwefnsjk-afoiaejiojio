//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LOCATIONS 100

typedef struct {
    double latitude;
    double longitude;
    char name[50];
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPS;

void initGPS(GPS *gps) {
    gps->count = 0;
}

void addLocation(GPS *gps, double latitude, double longitude, const char *name) {
    if (gps->count < MAX_LOCATIONS) {
        gps->locations[gps->count].latitude = latitude;
        gps->locations[gps->count].longitude = longitude;
        strncpy(gps->locations[gps->count].name, name, sizeof(gps->locations[gps->count].name) - 1);
        gps->count++;
    } else {
        printf("Maximum locations reached.\n");
    }
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371e3; // Earth's radius in meters
    double phi1 = lat1 * M_PI / 180;
    double phi2 = lat2 * M_PI / 180;
    double delta_phi = (lat2 - lat1) * M_PI / 180;
    double delta_lambda = (lon2 - lon1) * M_PI / 180;

    double a = sin(delta_phi / 2) * sin(delta_phi / 2) +
               cos(phi1) * cos(phi2) *
               sin(delta_lambda / 2) * sin(delta_lambda / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c; // Result in meters
}

void displayDirections(Location *current, Location *destination) {
    printf("From %s to %s:\n", current->name, destination->name);
    
    double distance = haversine(current->latitude, current->longitude,
                                 destination->latitude, destination->longitude);
    printf("Distance: %.2f meters\n", distance);
    
    // Basic directional hint based on latitude and longitude differences
    if (current->latitude < destination->latitude) {
        printf("Head North.\n");
    } else if (current->latitude > destination->latitude) {
        printf("Head South.\n");
    }
    
    if (current->longitude < destination->longitude) {
        printf("Then Head East.\n");
    } else if (current->longitude > destination->longitude) {
        printf("Then Head West.\n");
    }
}

int main() {
    GPS gps;
    initGPS(&gps);

    addLocation(&gps, 40.7128, -74.0060, "New York"); // New York
    addLocation(&gps, 34.0522, -118.2437, "Los Angeles"); // Los Angeles
    addLocation(&gps, 41.8781, -87.6298, "Chicago"); // Chicago
    addLocation(&gps, 51.5074, -0.1278, "London"); // London
    addLocation(&gps, 48.8566, 2.3522, "Paris"); // Paris

    double currentLat, currentLon;
    char destName[50];

    printf("Enter your current location (latitude longitude): ");
    scanf("%lf %lf", &currentLat, &currentLon);
    
    Location *currentLocation = NULL;

    for (int i = 0; i < gps.count; i++) {
        if (fabs(gps.locations[i].latitude - currentLat) < 0.0001 &&
            fabs(gps.locations[i].longitude - currentLon) < 0.0001) {
            currentLocation = &gps.locations[i];
            break;
        }
    }

    if (currentLocation == NULL) {
        printf("Error: Current location not found in GPS.\n");
        return 1;
    }

    printf("Enter your destination name: ");
    scanf("%s", destName);
    
    Location *destinationLocation = NULL;

    for (int i = 0; i < gps.count; i++) {
        if (strcmp(gps.locations[i].name, destName) == 0) {
            destinationLocation = &gps.locations[i];
            break;
        }
    }

    if (destinationLocation == NULL) {
        printf("Error: Destination not found in GPS.\n");
        return 1;
    }

    displayDirections(currentLocation, destinationLocation);
    return 0;
}