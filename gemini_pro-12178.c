//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} Location;

typedef struct {
    Location currentLocation;
    Location destinationLocation;
    double speed;
    double bearing;
} NavigationState;

void initializeNavigationState(NavigationState *navState, double startLatitude, double startLongitude, double startAltitude, double destLatitude, double destLongitude, double destAltitude, double speed, double bearing) {
    navState->currentLocation.latitude = startLatitude;
    navState->currentLocation.longitude = startLongitude;
    navState->currentLocation.altitude = startAltitude;
    navState->destinationLocation.latitude = destLatitude;
    navState->destinationLocation.longitude = destLongitude;
    navState->destinationLocation.altitude = destAltitude;
    navState->speed = speed;
    navState->bearing = bearing;
}

void updateNavigationState(NavigationState *navState) {
    double deltaLatitude = navState->destinationLocation.latitude - navState->currentLocation.latitude;
    double deltaLongitude = navState->destinationLocation.longitude - navState->currentLocation.longitude;
    double deltaAltitude = navState->destinationLocation.altitude - navState->currentLocation.altitude;
    double distance = sqrt(deltaLatitude * deltaLatitude + deltaLongitude * deltaLongitude + deltaAltitude * deltaAltitude);
    double timeToDestination = distance / navState->speed;
    double newLatitude = navState->currentLocation.latitude + (deltaLatitude / distance) * navState->speed * timeToDestination;
    double newLongitude = navState->currentLocation.longitude + (deltaLongitude / distance) * navState->speed * timeToDestination;
    double newAltitude = navState->currentLocation.altitude + (deltaAltitude / distance) * navState->speed * timeToDestination;
    navState->currentLocation.latitude = newLatitude;
    navState->currentLocation.longitude = newLongitude;
    navState->currentLocation.altitude = newAltitude;
}

void printNavigationState(NavigationState *navState) {
    printf("Current location: %.6f, %.6f, %.6f\n", navState->currentLocation.latitude, navState->currentLocation.longitude, navState->currentLocation.altitude);
    printf("Destination location: %.6f, %.6f, %.6f\n", navState->destinationLocation.latitude, navState->destinationLocation.longitude, navState->destinationLocation.altitude);
    printf("Speed: %.2f m/s\n", navState->speed);
    printf("Bearing: %.2f degrees\n", navState->bearing);
}

int main() {
    NavigationState navState;
    initializeNavigationState(&navState, 51.507351, -0.127758, 0.0, 51.507593, -0.128050, 0.0, 1.0, 0.0);
    for (int i = 0; i < 100; i++) {
        updateNavigationState(&navState);
        printNavigationState(&navState);
    }
    return 0;
}